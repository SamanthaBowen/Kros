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

#ifndef Kros_Aux_X11_Client_hpp
#define Kros_Aux_X11_Client_hpp

#include <atomic>
#include <memory>
#include <mutex>
#include <thread>

#include <boost/endian/conversion.hpp>

#include <Kros/Utils/Text/utf.hpp>

#include "TrueServer.hpp"
#include "LowProtocol/Channel.hpp"

namespace Kros::Aux::X11
{
	class Listener;
	class Server;
	class TrueServer;

	class Client
	{
		friend class X11::Server;
		friend class X11::TrueServer;

		public:
			~Client();

			Server &GetServer();
			TrueServer &GetTrueServer();

			boost::endian::order GetEndian() const;

			uint64_t GuessFullSequenceNumber() const;
			uint64_t GetFullSequenceNumber(uint16_t part) const;
			void SendResponse(const Protocol::Response &response);
		private:
			Server *mServer;
			TrueServer mTrueServer;
			std::thread mThread;

			std::atomic_bool mRunning;
			int mClientFd;

			std::unique_ptr<LowProtocol::Channel> mChannel;

			boost::endian::order mEndian;
			uint64_t mRequestSequenceNumber;

			std::mutex mWriteMutex;

			Client(Server *server, int fd);
			void HandleThread();

			std::unique_ptr<Protocol::SetupRequest> ReceiveSetupRequest();
			void SendSetupResponse(const Protocol::SetupResponse &setupResponse);
			std::unique_ptr<Protocol::Request> TryReceiveRequest();

			void HandleUnexpectedResponse();
	};

	inline Server &Client::GetServer()
	{
		return *mServer;
	}

	inline TrueServer &Client::GetTrueServer()
	{
		return mTrueServer;
	}

	inline boost::endian::order Client::GetEndian() const
	{
		return mEndian;
	}
}

#endif
