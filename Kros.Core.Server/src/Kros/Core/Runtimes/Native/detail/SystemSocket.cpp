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

#include "SystemSocket.hpp"

#include <filesystem>
#include <functional>
#include <thread>

#include <unistd.h>
#include <sys/socket.h>
#include <sys/un.h>

#include <Kros/Utils/Posix/PosixError.hpp>
#include "Kros/Core/detail/ContextScope.hpp"
#include "Kros/Core/Contexts/EntryContext.hpp"

#include "LinuxRuntime.hpp"
#include "GnuLinuxRuntimeManager.hpp"

using namespace std;
using namespace Kros::Utils::Posix;
using namespace Kros::Core::detail;
using namespace Kros::Core::Native::detail;

namespace
{
	constexpr const char SocketPath[] = "/tmp/.Kros/System.socket";
	constexpr const int SocketListenBacklog = 128;

	struct KrosSystemSocketAddress
	{
		sa_family_t sun_family = AF_UNIX;
		char sun_path
		[
			max(sizeof(declval<sockaddr_un>().sun_path), sizeof(SocketPath)) / sizeof(char)
		] =
			"/tmp/.Kros/System.socket";
	};

	int CreateKrosSystemSocket()
	{
		int fd = check(socket(AF_UNIX, SOCK_STREAM | SOCK_CLOEXEC, 0));

		KrosSystemSocketAddress address;

		filesystem::remove(SocketPath);
		check(bind(fd, (const sockaddr*)(&address), sizeof(address)));

		const int trueInt = true;
		check(setsockopt(fd, SOL_SOCKET, SO_PASSCRED, &trueInt, sizeof(trueInt)));

		return fd;
	}
}

struct SystemSocket::Impl
{
	GnuLinuxRuntimeManager* Manager;
	int Fd;
	thread Thread;

	void HandleThread()
	{
		check(listen(Fd, SocketListenBacklog));

		while (true)
		{
			int error;
			const int channelFd = check(accept4(Fd, nullptr, nullptr, SOCK_CLOEXEC), error);

			if (error == 0)
			{
				ucred credentials;
				socklen_t credentialsLength = sizeof(credentials);
				check(getsockopt(channelFd, SOL_SOCKET, SO_PEERCRED, &credentials, &credentialsLength));

				if (auto runtime = Manager->TryGetRuntimeByPid(credentials.pid))
				{
					ContextScope ctx { runtime->GetEntryContext() };
					runtime->AddChannel(channelFd);
				}
				else
					check(close(channelFd));
			}
			else if (error == EINVAL)
				break;
			else if (error == EINTR)
				break;
			else
				throw system_error(make_error_code(errc(error)));
		}
	}
};

SystemSocket::SystemSocket(GnuLinuxRuntimeManager* manager) :
	mImpl(unique_ptr<Impl>(new Impl()))
{
	filesystem::create_directory("/tmp/.Kros");

	mImpl->Manager = manager;
	mImpl->Fd = CreateKrosSystemSocket();
	mImpl->Thread = thread(bind(&Impl::HandleThread, mImpl.get()));
}

SystemSocket::~SystemSocket()
{
	const auto fd = mImpl->Fd;

	unlink(SocketPath);
	shutdown(fd, SHUT_RD);
	mImpl->Thread.join();
	close(fd);

	filesystem::remove(SocketPath);
	filesystem::remove("/tmp/.Kros");
}

int SystemSocket::GetPosixFileDescriptor()
{
	return mImpl->Fd;
}
