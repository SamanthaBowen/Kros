#ifndef Unicorn_Aux_X11_TrueServer_hpp
#define Unicorn_Aux_X11_TrueServer_hpp

#include <atomic>
#include <future>
#include <memory>
#include <thread>
#include <unordered_map>

#include <Unicorn/Utils/Threadsafe/threadsafe_queue.hpp>

#include "Protocol/Channel.hpp"
#include "Protocol/SetupRequest.hpp"
#include "Protocol/SetupResponse.hpp"

namespace Unicorn
{
namespace Aux
{
namespace X11
{
	class Client;

	namespace Protocol
	{
		class SetupRequest;
		class Request;
		class Response;
	}

	class TrueServer
	{
		friend class X11::Client;

		public:
			TrueServer();
			~TrueServer();

			Protocol::Channel &GetChannel();

			std::unique_ptr<Protocol::SetupResponse> Setup(const Protocol::SetupRequest &setupRequest);
			void SendWithoutExpectingResponse(const Protocol::Request &request);
			std::future<std::unique_ptr<Protocol::Response>> SendExpectingResponse(const Protocol::Request &request);
			std::unique_ptr<Protocol::Response> TryGetUnexpectedResponse();
		private:
			using ResponsePromise = std::promise<std::unique_ptr<Protocol::Response>>;

			struct ResponseExpectation
			{
				uint16_t SequenceNumber;
				ResponsePromise Promise;

				ResponseExpectation(uint64_t sequenceNumber);
				ResponseExpectation(uint64_t sequenceNumber, ResponsePromise &&promise);
			};

			std::thread mThread;

			std::atomic_bool mRunning;
			int mFd;

			std::unique_ptr<Protocol::Channel> mChannel;

			Utils::Threadsafe::threadsafe_queue<ResponseExpectation> mExpectations;
			Utils::Threadsafe::threadsafe_queue<std::unique_ptr<Protocol::Response>> mUnexpectedResponses;
			std::unordered_map<uint16_t, ResponsePromise> mInternalPromises;

			boost::endian::order mEndian;
			uint64_t mRequestSequenceNumber;

			void HandleThread();

			void SendSetupRequest(const Protocol::SetupRequest &setupRequest);
			std::unique_ptr<Protocol::SetupResponse> ReceiveSetupResponse();
			void SendRequest(const Protocol::Request &request);
			std::unique_ptr<Protocol::Response> TryReceiveResponse();
	};

	inline TrueServer::ResponseExpectation::ResponseExpectation(uint64_t sequenceNumber) :
		SequenceNumber(sequenceNumber % std::numeric_limits<decltype(SequenceNumber)>::max())
	{
	}

	inline TrueServer::ResponseExpectation::ResponseExpectation(uint64_t sequenceNumber, TrueServer::ResponsePromise &&promise) :
		SequenceNumber(sequenceNumber % std::numeric_limits<decltype(SequenceNumber)>::max()),
		Promise(std::move(promise))
	{
	}

	inline Protocol::Channel &TrueServer::GetChannel()
	{
		return *mChannel;
	}
}
}
}

#endif
