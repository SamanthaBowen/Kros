#include "NativeRuntime.hpp"

#include <cstdlib>
#include <vector>

#include <boost/thread/thread.hpp>

#include <errno.h>
#include <fcntl.h>
#include <iostream>
#include <sys/socket.h>
#include <sys/wait.h>
#include <unistd.h>

#include <boost/filesystem/operations.hpp>

#include <Unicorn/Utils/Id.hpp>
#include <Unicorn/Utils/Posix/PosixError.hpp>

#include "detail/Channel.hpp"
#include "Unicorn/Core/ContextScope.hpp"
#include "Unicorn/Core/Symbolic/Codecs/IdCodec.hpp"

using namespace std;

using namespace boost::filesystem;

using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Posix;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Core::Native;
using namespace Unicorn::Core::Native::detail;
using namespace Unicorn::Core::Symbolic;
using namespace Unicorn::Core::Symbolic::Codecs;
using namespace Unicorn::Core::Symbolic::Expressions;

NativeRuntime::NativeRuntime(Info &&info) :
	mInfo(move(info)),
	mPid(0),
	mSocketFd()
{
	mExecutionDirectoryPath = unique_path(temp_directory_path() / "0.Unicorn.Core.Native.%%%%%%%%%%%%%%%%");
	cout << "Created execution directory \"" << mExecutionDirectoryPath.string() << "\"." << endl;
	create_directory(mExecutionDirectoryPath);
}

NativeRuntime::~NativeRuntime()
{
	remove_all(mExecutionDirectoryPath);

	// TODO: Catch exceptions in destructor and log.
	if (mPid != 0)
		throw logic_error("Internal Unicorn Error: Runtime destroyed before stopped.");
}

bool NativeRuntime::TryLocalEvaluateImpl(const Expression &expression, SymbolicObject &result)
{
	result = GetChannel().LocalEvaluateImpl(expression);
	return true;
}

void NativeRuntime::SetupExecutionDirectory()
{
	create_directory(mExecutionDirectoryPath / "bin");
	create_directory(mExecutionDirectoryPath / "lib");

	if (!mInfo.Executable)
		throw logic_error("Executable must be non-null.");

	mExecutablePath = mExecutionDirectoryPath / "bin" / "native runtime";
	copy_file("/proc/self/fd/" + to_string(mInfo.Executable->mPayloadFd), mExecutablePath);

	for (const auto &libraryPair : mInfo.LibraryIds)
	{
		auto libraryModule = GetModule<NativeModule>(libraryPair.second);

		if (!libraryModule)
			throw logic_error("Library must be non-null.");
		if (!libraryModule->GetIsExecutable())
			throw logic_error("Executable Module must have IsExecutable be true.");

		copy_file
		(
			"/proc/self/fd/" + to_string(libraryModule->mPayloadFd),
			mExecutionDirectoryPath / "lib" / static_cast<const string &>(libraryPair.first)
		);
	}
}

void NativeRuntime::HandleStart()
{
	if (mPid != 0)
		throw logic_error("Attempted to start a Native Runtime that was already running.");

	SetupExecutionDirectory();

	int socketPair[2];
	check(socketpair(AF_UNIX, SOCK_DGRAM , 0, socketPair));

	string executablePathStr = mExecutablePath.string();
	auto environment = mInfo.Environment;

	environment.push_back("LD_LIBRARY_PATH=" + (mExecutionDirectoryPath / "lib").string());

	auto childPid = fork();

	if (childPid == 0)
	{
		// Child

		try
		{
			// Move client's socket end's file descriptor.
			close(socketPair[1]);
			check(dup3(socketPair[0], SystemSocketFd, 0));
			close(socketPair[0]);

			// Turn args into a null-terminated array of cstrings.
			const char **args = new const char*[mInfo.Args.size() + 1];
			size_t argI;
			for (argI = 0; argI < mInfo.Args.size(); ++argI)
				args[argI] = static_cast<const string &>(mInfo.Args[argI]).c_str();
			args[argI] = nullptr;

			// Turn environment into a null-terminated array of cstrings.
			const char **envs = new const char*[environment.size() + 1];
			size_t envI;
			for (envI = 0; envI < environment.size(); ++envI)
				envs[envI] = static_cast<const string &>(environment[envI]).c_str();
			envs[envI] = nullptr;

			// Execute.
			check(execve(executablePathStr.c_str(), const_cast<char**>(args), const_cast<char**>(envs)));

			// No need to clean up arrays, because we either successfully executed, or we are terminating soon.
		}
		catch (PosixError &ex)
		{
			cout << "Exception: " << ex.what() << endl;

			// Close client's socket end.
			close(SystemSocketFd);

			// TODO: Use IPC to send exception. Context::Throw(ex).
			quick_exit(1);
		}
	}
	else
	{
		// Parent

		mPid = childPid;

		close(socketPair[0]);
		mSocketFd = socketPair[1];
		int flags = fcntl(mSocketFd, F_GETFD);
		//flags |= O_NONBLOCK | O_CLOEXEC;
		flags |= O_CLOEXEC;
		check(fcntl(mSocketFd, F_SETFD, flags));

		mSocketThread = thread(&NativeRuntime::Run, this);
	}
}

void NativeRuntime::HandleStop()
{
	if (mPid != 0)
	{
		check(kill(mPid, SIGTERM));
		// TODO: Sleep for a bit.
		check(kill(mPid, SIGKILL));

		check(close(mSocketFd));
		// TODO: Close Channels?

		mPid = 0;
	}

	if (mSocketThread.joinable())
		mSocketThread.detach();
}

void NativeRuntime::Run()
{
	bool running = true;

	std::thread innerSocketThread(bind(&NativeRuntime::RunSocketThread, this));

	while (running)
	{
		// Check if the native process has ended.

		int status;

		if (waitpid(mPid, &status, WNOHANG) != 0)
		{
			if (WIFEXITED(status))
			{
				cout << "Client exited." << endl;

				shutdown(mSocketFd, SHUT_RDWR);

				running  = false;
				innerSocketThread.join();

				close(mSocketFd);
				mPid = 0;

				break;
			}
		}

		// Remove local threads that have ended.

		if (!mLocalChannelThreads.empty())
		{
			boost::thread localThreadToRemove;

			if (mLocalChannelThreads.pop(localThreadToRemove))
			{
				// Put it back if it hasn't finished.
				// TODO: This might not work. Confirm or something.
				if (!localThreadToRemove.try_join_for(boost::chrono::milliseconds(0)))
					mLocalChannelThreads.push(move(localThreadToRemove));
			}
		}
	}

	Stop();
}

void NativeRuntime::RunSocketThread()
{
	// Listen for new local threads created by the native process.

	pid_t tid;

	while (check(recv(mSocketFd, &tid, sizeof(tid), 0)) == (sizeof(tid)))
	{
		if (tid < 0)
		{
			switch (tid)
			{
				case ListenPseudoTid:
				{
					uint8_t response;
					promise<detail::Channel> promise;

					// If any request are in the queue,
					if (mRemoteChannelRequests.pop(promise))
					{
						response = 1;
						send(mSocketFd, &response, sizeof(response), 0);

						if (check(recv(mSocketFd, &tid, sizeof(tid), 0)) == (sizeof(tid)))
							promise.set_value(Channel(this, tid));
					}
					else
					{
						// If there are no requests, let the client know we are good.

						response = 0;
						check(send(mSocketFd, &response, sizeof(response), 0));
					}
				}
					break;
				case ImportInterfacePseudoTid:
					HandleImportInterface();
					break;
				case ExportInterfacePseudoTid:
					HandleExportInterface();
					break;
				case ImportSymbolPseudoTid:
					HandleImportSymbol();
					break;
				case ExportSymbolPseudoTid:
					HandleExportSymbol();
					break;
				default:
					throw logic_error("Invalid Runtime Command");
					break;
			}
		}
		else
			mLocalChannelThreads.emplace(bind(&NativeRuntime::RunLocalThread, this, tid));
	}
}

void NativeRuntime::RunLocalThread(pid_t tid)
{
	ContextScope scope(shared_from_this());

	mChannelPtr.reset(new Channel(this, tid));
	auto *channel = mChannelPtr.get();

	while (channel->GetIsConnected())
	{
		try
		{
			channel->ListenOne();
		}
		catch (const PosixError &ex)
		{
			// TODO: Check if PosixError is due to broken connection or not.
		}
	}
}

void NativeRuntime::HandleImportInterface()
{
	size_t messageSize;

	check(read(mSocketFd, &messageSize, sizeof(messageSize)));
	unique_ptr<char[]> message(new char[messageSize]);
	check(read(mSocketFd, message.get(), messageSize));
	const char *messagePtr = message.get();

	Id id = IdCodec().Read<Id>(messagePtr);

	auto interfaceHalfIndex = GetInterfaceHalfIndex(ImportInterface(id));
	check(write(mSocketFd, &interfaceHalfIndex, sizeof(interfaceHalfIndex)));
}

void NativeRuntime::HandleExportInterface()
{
	size_t messageSize;

	check(read(mSocketFd, &messageSize, sizeof(messageSize)));
	unique_ptr<char[]> message(new char[messageSize]);
	check(read(mSocketFd, message.get(), messageSize));
	const char *messagePtr = message.get();

	Id id = IdCodec().Read<Id>(messagePtr);

	auto interfaceHalfIndex = GetInterfaceHalfIndex(ExportInterface(id));
	check(write(mSocketFd, &interfaceHalfIndex, sizeof(interfaceHalfIndex)));
}

void NativeRuntime::HandleImportSymbol()
{
	size_t messageSize;

	check(read(mSocketFd, &messageSize, sizeof(messageSize)));
	unique_ptr<char[]> message(new char[messageSize]);
	check(read(mSocketFd, message.get(), messageSize));
	const char *messagePtr = message.get();

	Symbol supersymbol = GetSymbol(PrimitiveCodec<uint64_t>().Read<uint64_t>(messagePtr));
	auto name = Utf8Codec().Read<utf8>(messagePtr);

	uint32_t halfIndex = GetSymbolHalfIndex(supersymbol.GetSubsymbol(name));
	check(write(mSocketFd, &halfIndex, sizeof(halfIndex)));
}

void NativeRuntime::HandleExportSymbol()
{
	size_t messageSize;

	check(read(mSocketFd, &messageSize, sizeof(messageSize)));
	unique_ptr<char[]> message(new char[messageSize]);
	check(read(mSocketFd, message.get(), messageSize));
	const char *messagePtr = message.get();

	Symbol supersymbol = GetSymbol(PrimitiveCodec<uint64_t>().Read<uint64_t>(messagePtr));
	auto name = Utf8Codec().Read<utf8>(messagePtr);

	uint32_t halfIndex = GetSymbolHalfIndex(supersymbol.GetOrCreateSubsymbol(name));
	check(write(mSocketFd, &halfIndex, sizeof(halfIndex)));
}

Channel &NativeRuntime::GetChannel()
{
	if (mChannelPtr.get())
		return *(mChannelPtr.get());
	else
	{
		promise<Channel> promise;
		auto future = promise.get_future();

		mRemoteChannelRequests.push(move(promise));

		mChannelPtr.reset(new Channel(future.get()));
		return *(mChannelPtr.get());
	}
}
