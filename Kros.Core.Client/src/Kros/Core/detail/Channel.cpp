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

#include <fcntl.h>
#include <poll.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/un.h>

#include <Kros/Utils/Posix/PosixError.hpp>

#include <Kros/Core/Symbolic/InterfaceDefinition.hpp>
#include <Kros/Core/Symbolic/detail/Serializers/Integers.hpp>
#include <Kros/Core/Symbolic/detail/Serializers/Opaques.hpp>
#include <Kros/Core/Symbolic/detail/Serializers/Reflection.hpp>
#include <Kros/Core/Symbolic/detail/Serializers/Types.hpp>
#include <Kros/Core/Symbolic/detail/Serializers/Misc.hpp>

extern "C"
{
	#include <ancillary.h>
}

using namespace std;
using namespace boost::signals2;
using namespace Kros::Utils;
using namespace Kros::Utils::Posix;
using namespace Kros::Core;
using namespace Kros::Core::detail;
using namespace Kros::Core::Native::detail;

namespace
{
	struct KrosSystemSocketAddress
	{
		sa_family_t sun_family = AF_UNIX;
		char sun_path
		[
			max(sizeof(declval<sockaddr_un>().sun_path), sizeof(SystemSocketPath)) / sizeof(char)
		] =
			"/tmp/.Kros/System.socket";
	};

	int OpenKrosSystemSocket()
	{
		int fd = check(socket(AF_UNIX, SOCK_STREAM | SOCK_CLOEXEC, 0));

		KrosSystemSocketAddress address;
		check(connect(fd, (const sockaddr*)(&address), sizeof(address)));

		return fd;
	}
}

struct Channel::Impl
{
	int Fd;
	int CancelPipeReadFd;
	int CancelPipeWriteFd;
};

Channel::Channel() :
	Channel(OpenKrosSystemSocket())
{
}

Channel::Channel(int fd) :
	mImpl(unique_ptr<Channel::Impl>(new Channel::Impl()))
{
	mImpl->Fd = fd;

	int cancelPipeFds[2];
	pipe2(cancelPipeFds, O_NONBLOCK | O_CLOEXEC);

	mImpl->CancelPipeReadFd = cancelPipeFds[0];
	mImpl->CancelPipeWriteFd = cancelPipeFds[1];
}

Channel::~Channel()
{
	Close();
}

namespace
{
	bool CancelableRecv(int socketFd, int cancelFd, void* buffer, size_t length)
	{
		array<pollfd, 2> pollfds;

		pollfds[0].fd = socketFd;
		pollfds[0].events = POLLIN;
		pollfds[0].revents = 0;
		pollfds[1].fd = cancelFd;
		pollfds[1].events = POLLIN;
		pollfds[1].revents = 0;

		check(poll(pollfds.data(), pollfds.size(), -1));

		if (pollfds[0].revents != 0)
		{
			check(recv(socketFd, buffer, length, 0));
			return true;
		}
		else if (pollfds[1].revents != 0)
		{
			uint8_t cancelByte;
			check(read(cancelFd, &cancelByte, sizeof(cancelByte)));
			return false;
		}
		else
			throw logic_error("Internal Kros Error: Unexpected poll behavior.");
	}

	void FlushCancels(int cancelFd)
	{
		while (true)
		{
			int error;
			uint8_t cancelByte;

			// TODO: The "error" parameter should be a pointer, not a reference.
			const auto size = check(read(cancelFd, &cancelByte, sizeof(cancelByte)), error);

			if (error != 0)
				return;
		}
	}

	vector<uint8_t> RecvChunk(int fd)
	{
		uint8_t sizeBuffer[sizeof(uint64_t)/sizeof(uint8_t)];
		check(recv(fd, &sizeBuffer, sizeof(sizeBuffer), 0));

		array_view<uint8_t> sizeBufferView = sizeBuffer;
		const auto size = Serializer<uint64_t>::Read(sizeBufferView, nullptr);

		vector<uint8_t> data(size);
		check(recv(fd, data.data(), data.size()/sizeof(uint8_t), 0));

		return data;
	}

	void SendChunk(int fd, const vector<uint8_t>& data)
	{
		vector<uint8_t> sizeBuffer;
		Serializer<uint64_t>::Write(sizeBuffer, nullptr, data.size());
		check(send(fd, sizeBuffer.data(), sizeBuffer.size(), 0));

		check(send(fd, data.data(), data.size(), 0));
	}
}

void Channel::Close()
{
	const int fd = mImpl->Fd;

	const Command command = Command::Close;
	check(send(fd, &command, sizeof(command), 0));

	close(mImpl->Fd);
	close(mImpl->CancelPipeReadFd);
	close(mImpl->CancelPipeWriteFd);
}

void Channel::CancelReadEvent()
{
	const uint8_t cancelByte = 0x00;

	check(write(mImpl->CancelPipeWriteFd, &cancelByte, sizeof(cancelByte)));
}

Channel Channel::Clone()
{
	const int fd = mImpl->Fd;

	const Command command = Command::Clone;
	check(send(fd, &command, sizeof(command), 0));

	int cloneFd;
	check(ancil_recv_fds(fd, &cloneFd, 1));

	return Channel(cloneFd);
}

shared_ptr<Context> Channel::GetContext()
{
	const int fd = mImpl->Fd;

	const Command command = Command::GetContext;
	check(send(fd, &command, sizeof(command), 0));

	const auto data = RecvChunk(fd);
	array_view<uint8_t> dataView = array_view<uint8_t>(data.data(), data.size());

	return Serializer<shared_ptr<Context>>::Read(dataView, nullptr);
}

// TODO: void Channel::SetContext(const std::shared_ptr<Context>& context);

Channel::Event Channel::ReadEvent()
{
	const int fd = mImpl->Fd;

	const Command command = Command::ReadEvent;
	check(send(fd, &command, sizeof(command), 0));

	EventType eventType;

	if (!CancelableRecv(fd, mImpl->CancelPipeReadFd, &eventType, sizeof(eventType)))
		return Event { EventType::None };

	switch (eventType)
	{
		case EventType::InterfaceDefined:
		default:
			return Event { eventType, RecvChunk(fd) };
	}
}

unique_ptr<const InterfaceDefinition> Channel::TryGetInterfaceDefinition(const Interface& interface)
{
	const int fd = mImpl->Fd;

	const Command command = Command::GetInterfaceDefinition;
	check(send(fd, &command, sizeof(command), 0));

	vector<uint8_t> interfaceBuffer;
	Serializer<Interface>::Write(interfaceBuffer, nullptr, interface);
	SendChunk(fd, interfaceBuffer);

	const auto data = RecvChunk(fd);
	array_view<uint8_t> dataView = array_view<uint8_t>(data.data(), data.size());

	if (auto interfaceDefinition = Serializer<optional<InterfaceDefinition>>::Read(dataView, nullptr))
		return make_unique<const InterfaceDefinition>(move(*interfaceDefinition));
	else
		return nullptr;
}

OpaqueId Channel::GetOpaqueClassOpaqueId()
{
	const int fd = mImpl->Fd;

	const Command command = Command::GetOpaqueClassOpaqueId;
	check(send(fd, &command, sizeof(command), 0));

	ResponseType responseType;
	check(recv(fd, &responseType, sizeof(responseType), 0));

	switch (responseType)
	{
		case ResponseType::Result:
		{
			const auto data = RecvChunk(fd);
			array_view<uint8_t> dataView = array_view<uint8_t>(data.data(), data.size());

			return Serializer<OpaqueId>::Read(dataView, nullptr);
		}
		case ResponseType::Exception:
			// TODO: Specific exception.
			throw exception();
		default:
			throw logic_error("Internal Kros Error: Unexpected response type.");
	}
}

OpaqueClass Channel::GetOpaqueClass(OpaqueId id)
{
	const int fd = mImpl->Fd;

	const Command command = Command::GetOpaqueClass;
	check(send(fd, &command, sizeof(command), 0));

	vector<uint8_t> idBuffer;
	Serializer<OpaqueId>::Write(idBuffer, nullptr, id);
	check(send(fd, idBuffer.data(), idBuffer.size(), 0));

	ResponseType responseType;
	check(recv(fd, &responseType, sizeof(responseType), 0));

	switch (responseType)
	{
		case ResponseType::Result:
		{
			const auto data = RecvChunk(fd);
			array_view<uint8_t> dataView = array_view<uint8_t>(data.data(), data.size());

			return Serializer<OpaqueClass>::Read(dataView, nullptr);
		}
		case ResponseType::Exception:
			// TODO: Specific exception.
			throw exception();
		default:
			throw logic_error("Internal Kros Error: Unexpected response type.");
	}
}

void Channel::ReleaseOpaqueStub(OpaqueId id)
{
	const int fd = mImpl->Fd;

	const Command command = Command::ReleaseOpaqueStub;
	check(send(fd, &command, sizeof(command), 0));

	vector<uint8_t> idBuffer;
	Serializer<OpaqueId>::Write(idBuffer, nullptr, id);
	check(send(fd, idBuffer.data(), idBuffer.size(), 0));
}

void Channel::ReleaseOpaqueAccess(OpaqueId id)
{
	const int fd = mImpl->Fd;

	const Command command = Command::ReleaseOpaqueAccess;
	check(send(fd, &command, sizeof(command), 0));

	vector<uint8_t> idBuffer;
	Serializer<OpaqueId>::Write(idBuffer, nullptr, id);
	check(send(fd, idBuffer.data(), idBuffer.size(), 0));
}

Object Channel::Invoke(OpaqueId opaqueProcFuncId, Object argument)
{
	const int fd = mImpl->Fd;

	const Command command = Command::Invoke;
	check(send(fd, &command, sizeof(command), 0));

	vector<uint8_t> opaqueProcFuncBuffer;
	Serializer<OpaqueId>::Write(opaqueProcFuncBuffer, nullptr, opaqueProcFuncId);
	check(send(fd, opaqueProcFuncBuffer.data(), opaqueProcFuncBuffer.size(), 0));

	vector<uint8_t> argumentBuffer;
	Serializer<Object>::Write(argumentBuffer, nullptr, argument);
	SendChunk(fd, argumentBuffer);

	ResponseType responseType;
	check(recv(fd, &responseType, sizeof(responseType), 0));

	switch (responseType)
	{
		case ResponseType::Result:
		{
			const auto data = RecvChunk(fd);
			array_view<uint8_t> dataView = array_view<uint8_t>(data.data(), data.size());

			Object result = Serializer<Object>::Read(dataView, nullptr);
			return result;
		}
		case ResponseType::Exception:
			// TODO: Specific exception.
			throw exception();
		default:
			throw logic_error("Internal Kros Error: Unexpected response type.");
	}
}

OpaqueAccess Channel::CreateRuntimeOpaqueProcFunc()
{
	const int fd = mImpl->Fd;

	const Command command = Command::CreateRuntimeOpaqueProcFunc;
	check(send(fd, &command, sizeof(command), 0));

	ResponseType responseType;
	check(recv(fd, &responseType, sizeof(responseType), 0));

	switch (responseType)
	{
		case ResponseType::Result:
		{
			const auto data = RecvChunk(fd);
			array_view<uint8_t> dataView = array_view<uint8_t>(data.data(), data.size());

			OpaqueAccess result = Serializer<OpaqueAccess>::Read(dataView, nullptr);
			return result;
		}
		case ResponseType::Exception:
			// TODO: Specific exception.
			throw exception();
		default:
			throw logic_error("Internal Kros Error: Unexpected response type.");
	}
}

void Channel::NameAppInstanceOpaqueProcFunc(OpaqueId opaqueProcFuncId, Symbol symbol)
{
	const int fd = mImpl->Fd;

	const Command command = Command::NameAppInstanceOpaqueProcFunc;
	check(send(fd, &command, sizeof(command), 0));

	vector<uint8_t> opaqueProcFuncBuffer;
	Serializer<OpaqueId>::Write(opaqueProcFuncBuffer, nullptr, opaqueProcFuncId);
	check(send(fd, opaqueProcFuncBuffer.data(), opaqueProcFuncBuffer.size(), 0));

	vector<uint8_t> symbolBuffer;
	Serializer<Symbol>::Write(symbolBuffer, nullptr, move(symbol));
	SendChunk(fd, symbolBuffer);
}
