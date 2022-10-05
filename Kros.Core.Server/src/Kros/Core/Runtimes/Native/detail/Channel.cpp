#include "Channel.hpp"

#include <functional>

#include <unistd.h>
#include <sys/socket.h>

extern "C"
{
	#include <ancillary.h>
}

#include <Kros/Utils/Posix/PosixError.hpp>

#include <Kros/Core/Runtimes/Native/detail/Channels.hpp>
#include <Kros/Core/Symbolic/InterfaceDefinition.hpp>
#include <Kros/Core/Symbolic/OpaqueProcFunc.hpp>
#include <Kros/Core/Symbolic/detail/OpaqueManager.hpp>
#include <Kros/Core/Symbolic/detail/Serializers/Integers.hpp>
#include <Kros/Core/Symbolic/detail/Serializers/Reflection.hpp>
#include <Kros/Core/Symbolic/detail/Serializers/Opaques.hpp>
#include <Kros/Core/Symbolic/detail/Serializers/Types.hpp>
#include <Kros/Core/Symbolic/detail/Serializers/Misc.hpp>

#include "LinuxRuntime.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Utils::Posix;
using namespace Kros::Core::detail;
using namespace Kros::Core::Native::detail;

namespace
{
	void Provide(ObjectDataExtra* extra)
	{
		for (auto&& stub : extra->OpaqueStubs)
			OpaqueManager::Provide(move(stub));

		extra->OpaqueStubs.clear();
	}

	vector<uint8_t> RecvChunk(int fd, int& error)
	{
		error = 0;

		uint8_t sizeBuffer[sizeof(uint64_t)/sizeof(uint8_t)];
		check(recv(fd, &sizeBuffer, sizeof(sizeBuffer), 0), error);

		if (error != 0)
			return {};

		array_view<uint8_t> sizeBufferView = sizeBuffer;
		const auto size = Serializer<uint64_t>::Read(sizeBufferView, nullptr);
		vector<uint8_t> data(size);
		check(recv(fd, data.data(), data.size(), 0), error);

		if (error != 0)
			return data;

		return data;
	}

	void SendChunk(int fd, vector<uint8_t> data, int& error)
	{
		error = 0;

		vector<uint8_t> sizeBuffer;
		Serializer<uint64_t>::Write(sizeBuffer, nullptr, data.size());
		check(send(fd, sizeBuffer.data(), sizeBuffer.size(), 0), error);

		if (error != 0)
			return;

		check(send(fd, data.data(), data.size(), 0), error);

		if (error != 0)
			return;
	}
}

Channel::Channel(shared_ptr<LinuxRuntime> runtime, int fd)
{
	mRuntime = runtime.get();
	mFd = fd;

	mThread = thread(bind(&Channel::HandleThread, this, move(runtime)));
}

Channel::~Channel()
{
	shutdown(mFd, SHUT_RD);

	// If this thread is the channel's thread, then it is already exiting and we can just detach.
	if (mThread.get_id() == this_thread::get_id())
		mThread.detach();
	else
		mThread.join();

	close(mFd);
}

void Channel::HandleThread(shared_ptr<LinuxRuntime> runtime)
{
	Context::SetCurrent(move(runtime));

	while (true)
	{
		int error;
		Command command;

		const auto commandSize = check(recv(mFd, &command, sizeof(command), 0), error);

		if (error == EINVAL)
			break;
		else if (error == EPIPE)
			break;
		else if (error != 0)
			throw system_error(make_error_code(errc(error)));

		switch (command)
		{
			case Command::Close:
				error = EINVAL;
				break;
			// TODO: case Command::Cancel:
			case Command::Clone:
			{
				int cloneSockets[2];
				socketpair(AF_UNIX, SOCK_STREAM | SOCK_CLOEXEC, 0, cloneSockets);

				mRuntime->AddChannel(cloneSockets[0]);
				ancil_send_fds(mFd, &cloneSockets[1], 1);
				close(cloneSockets[1]);
			}
				break;
			case Command::GetContext:
			{
				vector<uint8_t> data;
				ObjectDataExtra extra;
				Serializer<shared_ptr<Context>>::Write(data, &extra, Context::GetCurrent());

				Provide(&extra);
				SendChunk(mFd, data, error);

				if (error != 0)
					break;
			}
				break;
			// TODO: case Command::ReadEvent:
			case Command::GetInterfaceDefinition:
			{
				const auto interfaceBuffer = RecvChunk(mFd, error);

				if (error != 0)
					break;

				auto interfaceBufferView = array_view<uint8_t>(interfaceBuffer.data(), interfaceBuffer.size());

				vector<uint8_t> data;
				ObjectDataExtra extra;
				const auto interfaceDefinition = Context::GetCurrent()->GetDomain()->TryGetInterfaceDefinition(Serializer<Interface>::Read(interfaceBufferView, nullptr));

				if (interfaceDefinition)
					Serializer<optional<InterfaceDefinition>>::Write(data, &extra, *interfaceDefinition);
				else
					Serializer<optional<InterfaceDefinition>>::Write(data, &extra, nullopt);

				Provide(&extra);
				SendChunk(mFd, data, error);
			}
				break;
			case Command::GetOpaqueClassOpaqueId:
			{
				const EventType eventType = EventType::Result;
				check(send(mFd, &eventType, sizeof(eventType), 0), error);

				if (error != 0)
					break;

				vector<uint8_t> data;
				ObjectDataExtra extra;
				Serializer<OpaqueId>::Write(data, &extra, ((shared_ptr<Opaque>)OpaqueClass::symbolic_type())->GetId());

				Provide(&extra);
				SendChunk(mFd, data, error);

				if (error != 0)
					break;
			}
				break;
			case Command::GetOpaqueClass:
			{
				array<uint8_t, sizeof(OpaqueId)> idBuffer;

				check(recv(mFd, idBuffer.data(), idBuffer.size(), 0), error);

				if (error != 0)
					break;

				auto idBufferView = array_view<uint8_t>(idBuffer.data(), idBuffer.size());
				const auto id = Serializer<OpaqueId>::Read(idBufferView, nullptr);

				// TODO: Handle Exception
				const auto& class_ = OpaqueManager::Use(id)->GetClass();

				const EventType eventType = EventType::Result;
				check(send(mFd, &eventType, sizeof(eventType), 0), error);

				if (error != 0)
					break;

				vector<uint8_t> data;
				ObjectDataExtra extra;

				Serializer<OpaqueClass>::Write(data, &extra, class_);

				Provide(&extra);
				SendChunk(mFd, data, error);

				if (error != 0)
					break;
			}
				break;
			case Command::ReleaseOpaque:
			{
				array<uint8_t, sizeof(OpaqueId)> idBuffer;
				check(recv(mFd, idBuffer.data(), idBuffer.size(), 0), error);

				if (error != 0)
					break;

				auto idBufferView = array_view<uint8_t>(idBuffer.data(), idBuffer.size());

				OpaqueManager::Release(Serializer<OpaqueId>::Read(idBufferView, nullptr));
			}
				break;
			case Command::Invoke:
			{
				array<uint8_t, sizeof(OpaqueId)> functionBuffer;
				check(recv(mFd, functionBuffer.data(), functionBuffer.size(), 0), error);

				if (error != 0)
					break;

				auto functionBufferView = array_view<uint8_t>(functionBuffer.data(), functionBuffer.size());
				auto function = Serializer<OpaqueProcFunc>::Read(functionBufferView, nullptr);

				const auto argumentBuffer = RecvChunk(mFd, error);

				if (error != 0)
					break;

				auto argumentBufferView = array_view<uint8_t>(argumentBuffer.data(), argumentBuffer.size());
				auto argument = Serializer<Object>::Read(argumentBufferView, nullptr);

				optional<Object> result;

				try
				{
					result.emplace(function.ApplyAndInvoke(argument));
				}
				catch (...)
				{
					auto exceptionPtr = current_exception();

					// TODO: Send exception.

					const EventType eventType = EventType::Exception;
					check(send(mFd, &eventType, sizeof(eventType), 0), error);

					if (error != 0)
						break;
				}

				if (result)
				{
					const EventType eventType = EventType::Result;
					check(send(mFd, &eventType, sizeof(eventType), 0), error);

					if (error != 0)
						break;

					vector<uint8_t> resultBuffer;
					ObjectDataExtra extra;

					Serializer<Object>::Write(resultBuffer, &extra, *result);

					Provide(&extra);
					SendChunk(mFd, resultBuffer, error);
				}
			}
				break;
			default:
				// Shutdown the channel.
				cerr << "server channel invalid command" << endl;
				mRuntime->RemoveChannel(this);
				return;
		}

		if (error == EINVAL)
			break;
		else if (error == EPIPE)
			break;
		else if (error != 0)
			throw system_error(make_error_code(errc(error)));
	}

	// TODO: Remove when error.
	mRuntime->RemoveChannel(this);
}
