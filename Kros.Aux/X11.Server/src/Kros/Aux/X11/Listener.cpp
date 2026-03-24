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

#include <cerrno>
#include <cstring>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <Kros/Aux/X11/Listener.hpp>
#include <Kros/Utils/Posix/PosixError.hpp>

#include "Client.hpp"

using namespace std;

using namespace Kros::Utils::Text;
using namespace Kros::Utils::Posix;

using namespace Kros::Aux::X11;

Listener::Listener() :
	mSocketFd(),
	mDisplayNumber(0)
{
	utf8 displays = "/tmp/.X11-unix";

	mSocketFd = check(socket(AF_UNIX, SOCK_STREAM, 0));
	sockaddr_un socketAddr;
	socketAddr.sun_family = AF_UNIX;

	/*
	while (true)
	{
		mSocketPath = displays + "/" + ("X" + std::to_string(mDisplayNumber));
		auto pathStr = mSocketPath;

		strncpy(socketAddr.sun_path, pathStr.c_str(), sizeof(socketAddr.sun_path)/sizeof(char));

		if (::bind(mSocketFd, (const sockaddr*)(&socketAddr), sizeof(socketAddr)) != -1)
			break;
		else
		{
			auto error = errno;

			// Only throw if we can't just try a different path.
			if (error != EADDRINUSE)
				throw PosixError(error);
		}

		++mDisplayNumber;
	}
	*/
	{
		mDisplayNumber = 1;
		mSocketPath = displays + "/" + ("X" + std::to_string(mDisplayNumber));
		auto pathStr = mSocketPath;

		strncpy(socketAddr.sun_path, pathStr.c_str(), sizeof(socketAddr.sun_path)/sizeof(char));

		unlink(mSocketPath.c_str());
		if (::bind(mSocketFd, (const sockaddr*)(&socketAddr), sizeof(socketAddr)) == -1)
			throw PosixError(errno);
	}
}

Listener::~Listener()
{
	unlink(mSocketPath.c_str());
	shutdown(mSocketFd, SHUT_RDWR);
	check(close(mSocketFd));
}

int Listener::GetDisplayNumber()
{
	return mDisplayNumber;
}

void Listener::Listen()
{
	check(listen(mSocketFd, 8));

	while (true)
	{
		sockaddr_un clientAddr;
		socklen_t clientAddrSize = sizeof(clientAddr);

		auto clientFd = check(accept(mSocketFd, (sockaddr*)(&clientAddr), &clientAddrSize));

		cout << "Accept" << endl;

		mServer.AddClient(clientFd);
	}
}
