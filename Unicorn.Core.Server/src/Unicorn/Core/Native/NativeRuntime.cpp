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

#include <Unicorn/Utils/Id.hpp>
#include <Unicorn/Utils/Posix/PosixError.hpp>

#include "detail/Channel.hpp"
#include "Unicorn/Core/Symbolic/Codecs/IdCodec.hpp"

using namespace std;

using namespace boost::iostreams;

using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Posix;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Core::Native;
using namespace Unicorn::Core::Native::detail;
using namespace Unicorn::Core::Symbolic;
using namespace Unicorn::Core::Symbolic::Codecs;

static constexpr int ExecutableFd = NativeRuntime::ReservedFileDescriptors[1];

NativeRuntime::NativeRuntime(utf8 &&executablePath, vector<utf8> &&args, vector<utf8> &&environment) :
	mExecutableFd(),
	mArgs(args),
	mEnvironment(environment),
	mPid(0),
	mSocketFd()
{
	// If an exception is thrown, the NativeRuntime is never created and, therefore, mExecutableFd will always be correctly reserved.
	mExecutableFd =
		check
		(
			open
			(
				static_cast<const string &>(executablePath).c_str(),
				O_RDONLY | O_CLOEXEC
			)
		);
}

NativeRuntime::~NativeRuntime()
{
	check(close(mExecutableFd));

	// TODO: Catch exceptions in destructor and log.
	if (mPid == 0)
		throw logic_error("Internal Unicorn Error: Runtime destroyed before stopped.");
}

void NativeRuntime::HandleStart()
{
	int socketPair[2];
	check(socketpair(AF_UNIX, SOCK_DGRAM , 0, socketPair));

	auto childPid = fork();

	if (childPid == 0)
	{
		// Child

		try
		{
			close(socketPair[1]);
			check(dup3(socketPair[0], SystemSocketFd, 0));
			close(socketPair[0]);

			// For security/privacy, the executable is moved to a uninformative file descriptor.
			check(dup3(mExecutableFd, ExecutableFd, O_CLOEXEC));
			close(mExecutableFd);

			const char **args = new const char*[mArgs.size() + 1];
			size_t argI;
			for (argI = 0; argI < mArgs.size(); ++argI)
				args[argI] = static_cast<const string &>(mArgs[argI]).c_str();
			args[argI] = nullptr;

			const char **envs = new const char*[mEnvironment.size() + 1];
			size_t envI;
			for (envI = 0; envI < mEnvironment.size(); ++envI)
				envs[envI] = static_cast<const string &>(mEnvironment[envI]).c_str();
			envs[envI] = nullptr;

			check(fexecve(ExecutableFd, const_cast<char**>(args), const_cast<char**>(envs)));

			// No need to clean up arrays, because we either successfully executed, or we are terminating soon.
		}
		catch (PosixError &ex)
		{
			cout << "Exception: " << ex.what() << endl;

			close(SystemSocketFd);
			close(ExecutableFd);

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

		mSocket.open(file_descriptor(mSocketFd, file_descriptor_flags::never_close_handle));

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
}

void NativeRuntime::Run()
{
	bool running = true;

	while (running)
	{
		// Check if the native process has ended.

		int status;

		if (waitpid(mPid, &status, WNOHANG) != 0)
		{
			if (WIFEXITED(status))
			{
				cout << "Client exited." << endl;

				running  = false;
				break;
			}
		}

		// Listen for new local threads created by the native process.

		pid_t tid;

		if (recv(mSocketFd, &tid, sizeof(tid), 0) == (sizeof(tid)))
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

							if (recv(mSocketFd, &tid, sizeof(tid), 0) == (sizeof(tid)))
								promise.set_value(Channel(this, tid));
						}
						else
						{
							// If there are no requests, let the client know we are good.

							response = 0;
							send(mSocketFd, &response, sizeof(response), 0);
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

		// Remove local threads that have ended.

		if (!mLocalChannelThreads.empty())
		{
			// Move-Remove
			boost::thread localThreadToRemove = move(mLocalChannelThreads.front());
			mLocalChannelThreads.pop();

			// Put it back if it hasn't finished.
			// TODO: This might not work. Confirm or something.
			if (!localThreadToRemove.try_join_for(boost::chrono::milliseconds(0)))
				mLocalChannelThreads.push(move(localThreadToRemove));
		}
	}
}

void NativeRuntime::RunLocalThread(pid_t tid)
{
	mChannelPtr.reset(new Channel(this, tid));
	auto *channel = mChannelPtr.get();

	while (channel->GetIsConnected())
	{
		// TODO: Handle evaluation requests.
	}
}

void NativeRuntime::HandleImportInterface()
{
	// TODO: Implement

	throw logic_error("Internal Unicorn Error: Unimplemented Import Interface");
}

void NativeRuntime::HandleExportInterface()
{
	Id id = IdCodec().Read<Id>(mSocket);
	auto interface = ExportInterface(id);
	PrimitiveCodec<uint32_t>().Write(GetInterfaceHalfIndex(interface), mSocket);
	flush(mSocket);
}

void NativeRuntime::HandleImportSymbol()
{
	Symbol supersymbol = GetSymbol(PrimitiveCodec<uint64_t>().Read<uint64_t>(mSocket));
	auto name = Utf8Codec().Read<utf8>(mSocket);

	PrimitiveCodec<uint32_t>().Write(GetSymbolHalfIndex(supersymbol.GetSubsymbol(name)), mSocket);
	flush(mSocket);
}

void NativeRuntime::HandleExportSymbol()
{
	Symbol supersymbol = GetSymbol(PrimitiveCodec<uint64_t>().Read<uint64_t>(mSocket));
	auto name = Utf8Codec().Read<utf8>(mSocket);

	PrimitiveCodec<uint32_t>().Write(GetSymbolHalfIndex(supersymbol.GetOrCreateSubsymbol(name)), mSocket);
	flush(mSocket);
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
