/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#include "Channel.hpp"

#include <functional>

#include <unistd.h>
#include <sys/socket.h>

extern "C"
{
	#include <ancillary.h>
}

#include <Kros/Utils/Posix/PosixError.hpp>

#include <Kros/Core/Domain.hpp>
#include <Kros/Core/Contexts/Context.hpp>
#include <Kros/Core/Runtimes/Native/detail/Channels.hpp>
#include <Kros/Core/Symbolic/InterfaceDefinition.hpp>
#include <Kros/Core/Symbolic/detail/Serializers/Integers.hpp>
#include <Kros/Core/Symbolic/detail/Serializers/Reflection.hpp>
#include <Kros/Core/Symbolic/detail/Serializers/Opaques.hpp>
#include <Kros/Core/Symbolic/detail/Serializers/Types.hpp>
#include <Kros/Core/Symbolic/detail/Serializers/Misc.hpp>
#include <Kros/Core/Symbolic/Opaques/OpaqueProcFunc.hpp>
#include <Kros/Core/Symbolic/Opaques/detail/OpaqueManager.hpp>

#include "LinuxRuntime.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Utils::Posix;
using namespace Kros::Core::detail;
using namespace Kros::Core::Native::detail;

namespace
{
	void Provide(ObjectDataMeta* meta)
	{
		for (auto&& access : meta->MoveOpaqueAccesses())
			OpaqueManager::Provide(move(access));

		for (auto&& stub : meta->MoveOpaqueStubs())
			OpaqueManager::Provide(move(stub));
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

	mThread = thread(bind(&Channel::HandleThread, this, move(runtime), Context::GetCurrent()));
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

void Channel::HandleThread(shared_ptr<LinuxRuntime> runtime, shared_ptr<Context> context)
{
	Context::SetCurrent(move(context));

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
				ObjectDataMeta meta;
				Serializer<shared_ptr<Context>>::Write(data, &meta, Context::GetCurrent());

				Provide(&meta);
				SendChunk(mFd, data, error);

				if (error != 0)
					break;
			}
				break;
			case Command::ReadEvent:
			{
				auto event = mRuntime->mEventQueue.Dequeue();

				if (auto eventInterfaceDefined = get_if<EventQueue::EventInterfaceDefined>(&event))
				{
					Context::SetCurrent(mRuntime->GetEntryContext());

					const EventType eventType = EventType::InterfaceDefined;
					check(send(mFd, &eventType, sizeof(eventType), 0), error);

					if (error != 0)
						break;

					vector<uint8_t> data;
					ObjectDataMeta meta;

					Serializer<InterfaceDefinition>::Write(data, &meta, *(eventInterfaceDefined->InterfaceDefinition));

					Provide(&meta);
					SendChunk(mFd, data, error);
				}
				else if (auto eventDelegatedEvaluation = get_if<EventQueue::EventDelegatedEvaluation>(&event))
				{
					Context::SetCurrent(eventDelegatedEvaluation->DelegatedEvaluation);

					const EventType eventType = EventType::DelegatedEvaluation;
					check(send(mFd, &eventType, sizeof(eventType), 0), error);

					if (error != 0)
						break;

					vector<uint8_t> data;
					ObjectDataMeta meta;

					Serializer<OpaqueAccess>::Write(data, &meta, eventDelegatedEvaluation->DelegatedEvaluation);

					Provide(&meta);
					SendChunk(mFd, data, error);
				}
				else if (auto eventRuntimeProvidedOpaqueReleased = get_if<EventQueue::EventRuntimeProvidedOpaqueReleased>(&event))
				{
					Context::SetCurrent(mRuntime->GetEntryContext());

					const EventType eventType = EventType::RuntimeProvidedOpaqueReleased;
					check(send(mFd, &eventType, sizeof(eventType), 0), error);

					if (error != 0)
						break;

					vector<uint8_t> data;
					ObjectDataMeta meta;

					Serializer<OpaqueId>::Write(data, &meta, eventRuntimeProvidedOpaqueReleased->OpaqueId);

					Provide(&meta);
					SendChunk(mFd, data, error);
				}
				else
				{
					throw std::logic_error("Event type not yet supported");
				}
			}
				break;
			case Command::GetInterfaceDefinition:
			{
				const auto interfaceBuffer = RecvChunk(mFd, error);

				if (error != 0)
					break;

				auto interfaceBufferView = array_view<uint8_t>(interfaceBuffer.data(), interfaceBuffer.size());

				vector<uint8_t> data;
				ObjectDataMeta meta;
				const auto interfaceDefinition = Context::GetCurrent()->GetDomain()->TryGetInterfaceDefinition(Serializer<Interface>::Read(interfaceBufferView, nullptr));

				if (interfaceDefinition)
					Serializer<optional<InterfaceDefinition>>::Write(data, &meta, *interfaceDefinition);
				else
					Serializer<optional<InterfaceDefinition>>::Write(data, &meta, nullopt);

				Provide(&meta);
				SendChunk(mFd, data, error);
			}
				break;
			case Command::GetOpaqueClassOpaqueId:
			{
				const ResponseType responseType = ResponseType::Result;
				check(send(mFd, &responseType, sizeof(responseType), 0), error);

				if (error != 0)
					break;

				vector<uint8_t> data;
				ObjectDataMeta meta;
				Serializer<OpaqueId>::Write(data, &meta, ((shared_ptr<Opaque>)OpaqueClass::symbolic_type())->GetId());

				Provide(&meta);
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
				auto access = Serializer<OpaqueAccess>::Read(idBufferView, nullptr);

				// TODO: Handle Exception
				const auto& class_ = OpaqueManager::GetOpaque(move(access))->GetClass();

				const ResponseType responseType = ResponseType::Result;
				check(send(mFd, &responseType, sizeof(responseType), 0), error);

				if (error != 0)
					break;

				vector<uint8_t> data;
				ObjectDataMeta meta;

				Serializer<OpaqueClass>::Write(data, &meta, class_);

				Provide(&meta);
				SendChunk(mFd, data, error);

				if (error != 0)
					break;
			}
				break;
			case Command::ReleaseOpaqueStub:
			{
				array<uint8_t, sizeof(OpaqueId)> idBuffer;
				check(recv(mFd, idBuffer.data(), idBuffer.size(), 0), error);

				if (error != 0)
					break;

				auto idBufferView = array_view<uint8_t>(idBuffer.data(), idBuffer.size());

				OpaqueManager::ReleaseStub(Serializer<OpaqueId>::Read(idBufferView, nullptr));
			}
				break;
			case Command::ReleaseOpaqueAccess:
			{
				array<uint8_t, sizeof(OpaqueId)> idBuffer;
				check(recv(mFd, idBuffer.data(), idBuffer.size(), 0), error);

				if (error != 0)
					break;

				auto idBufferView = array_view<uint8_t>(idBuffer.data(), idBuffer.size());

				OpaqueManager::ReleaseAccess(Serializer<OpaqueId>::Read(idBufferView, nullptr));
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

					const ResponseType responseType = ResponseType::Exception;
					check(send(mFd, &responseType, sizeof(responseType), 0), error);

					if (error != 0)
						break;
				}

				if (result)
				{
					const ResponseType responseType = ResponseType::Result;
					check(send(mFd, &responseType, sizeof(responseType), 0), error);

					if (error != 0)
						break;

					vector<uint8_t> resultBuffer;
					ObjectDataMeta meta;

					Serializer<Object>::Write(resultBuffer, &meta, *result);

					Provide(&meta);
					SendChunk(mFd, resultBuffer, error);
				}
			}
				break;
			case Command::CreateRuntimeOpaqueProcFunc:
			{
				optional<OpaqueProcFunc> result;

				try
				{
					result.emplace(mRuntime->CreateOpaqueProcFunc());
				}
				catch (...)
				{
					auto exceptionPtr = current_exception();

					// TODO: Send exception.

					const ResponseType responseType = ResponseType::Exception;
					check(send(mFd, &responseType, sizeof(responseType), 0), error);

					if (error != 0)
						break;
				}

				if (result)
				{
					const ResponseType responseType = ResponseType::Result;
					check(send(mFd, &responseType, sizeof(responseType), 0), error);

					if (error != 0)
						break;

					vector<uint8_t> resultBuffer;
					ObjectDataMeta meta;

					Serializer<OpaqueProcFunc>::Write(resultBuffer, &meta, *result);

					Provide(&meta);
					SendChunk(mFd, resultBuffer, error);
				}
			}
				break;
			case Command::RespondToDelegatedEvaluation:
			{
				ResponseType responseType;

				check(recv(mFd, &responseType, sizeof(responseType), 0), error);

				if (error != 0)
					break;

				auto delegatedEvaluation = dynamic_pointer_cast<DelegatedEvaluation>(Context::GetCurrent());

				switch (responseType)
				{
					case ResponseType::Result:
						{
							const auto resultBuffer = RecvChunk(mFd, error);

							if (error != 0)
								break;

							auto resultBufferView = array_view<uint8_t>(resultBuffer.data(), resultBuffer.size());
							auto result = Serializer<Object>::Read(resultBufferView, nullptr);

							if (delegatedEvaluation)
								delegatedEvaluation->SetResult(result);
							else
							{
								// Shutdown the channel.
								cerr << "server channel responding to nonexistant Delegated Evaluation" << endl;
								mRuntime->RemoveChannel(this);
							}
						}
						break;
					case ResponseType::Exception:
						if (delegatedEvaluation)
							delegatedEvaluation->SetException();
						else
						{
							// Shutdown the channel.
							cerr << "server channel responding to nonexistant Delegated Evaluation" << endl;
							mRuntime->RemoveChannel(this);
						}
						break;
				}
			}
				break;
			case Command::NameAppInstanceOpaqueProcFunc:
			{
				array<uint8_t, sizeof(OpaqueId)> functionBuffer;
				check(recv(mFd, functionBuffer.data(), functionBuffer.size(), 0), error);

				if (error != 0)
					break;

				auto functionBufferView = array_view<uint8_t>(functionBuffer.data(), functionBuffer.size());
				auto function = Serializer<OpaqueProcFunc>::Read(functionBufferView, nullptr);

				const auto symbolBuffer = RecvChunk(mFd, error);

				if (error != 0)
					break;

				auto symbolBufferView = array_view<uint8_t>(symbolBuffer.data(), symbolBuffer.size());
				auto symbol = Serializer<Symbol>::Read(symbolBufferView, nullptr);

				// TODO: Error Handling
				mRuntime->NameAppInstanceOpaqueProcFunc(move(function), move(symbol));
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
