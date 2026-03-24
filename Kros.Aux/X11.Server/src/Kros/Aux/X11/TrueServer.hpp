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

#ifndef Kros_Aux_X11_TrueServer_hpp
#define Kros_Aux_X11_TrueServer_hpp

#include <atomic>
#include <future>
#include <memory>
#include <thread>
#include <unordered_map>

#include <Kros/Utils/Threadsafe/threadsafe_queue.hpp>

#include "LowProtocol/Channel.hpp"
#include "Protocol/SetupRequest.hpp"
#include "Protocol/SetupResponse.hpp"
#include "Protocol/Response.hpp"

namespace Kros
{
namespace Aux
{
namespace X11
{
	class Client;
	class Server;

	namespace Protocol
	{
		class SetupRequest;
		class Request;
		class Response;
	}

	// TODO: Inherit from Server and only support one Client.
	class TrueServer
	{
		friend X11::Client;

		public:
			TrueServer(Server *server, Client *client);
			~TrueServer();

			std::unique_ptr<Protocol::SetupResponse> Setup(const Protocol::SetupRequest &setupRequest);
			void SendWithoutExpectingReply(const Protocol::Request &request);
			std::future<std::unique_ptr<Protocol::Response>> SendExpectingReply(const Protocol::Request &request);
			std::unique_ptr<Protocol::Response> TryGetUnexpectedResponse();
		private:
			using ResponsePromise = std::promise<std::unique_ptr<Protocol::Response>>;

			struct ResponseExpectation
			{
				uint16_t SequenceNumber;
				Protocol::MajorOpcode RequestMajorOpcode;
				uint8_t RequestMinorOpcode;
				ResponsePromise Promise;

				ResponseExpectation
				(
					uint64_t sequenceNumber,
					Protocol::MajorOpcode requestMajorOpcode,
					uint8_t requestMinorOpcode
				);

				ResponseExpectation(ResponseExpectation &&obj);
			};

			std::thread mThread;

			std::atomic_bool mRunning;
			int mFd;

			std::unique_ptr<LowProtocol::Channel> mChannel;

			Utils::Threadsafe::threadsafe_queue<ResponseExpectation> mExpectations;
			Utils::Threadsafe::threadsafe_queue<std::unique_ptr<Protocol::Response>> mUnexpectedResponses;
			std::unordered_map<uint16_t, ResponseExpectation> mInternalExpectations;

			Server *mServer;
			Client *mClient;
			boost::endian::order mEndian;
			uint64_t mRequestSequenceNumber;

			void HandleThread();

			uint64_t GetFullSequenceNumber(uint16_t part) const;

			void SendSetupRequest(const Protocol::SetupRequest &setupRequest);
			std::unique_ptr<Protocol::SetupResponse> ReceiveSetupResponse();
			void SendRequest(const Protocol::Request &request);
			std::unique_ptr<Protocol::Response> TryReceiveResponse();
			bool TryReceiveRawResponse(LowProtocol::RawResponsePtr &out);
	};
}
}
}

#endif
