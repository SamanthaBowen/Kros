#ifndef Unicorn_Aux_X11_TrueServer_hpp
#define Unicorn_Aux_X11_TrueServer_hpp

#include <atomic>
#include <future>
#include <memory>
#include <thread>
#include <unordered_map>

// HACK: <boost/next_prior.hpp> included to prevent compile error caused by <boost/lockfree/spsc_queue.hpp>.
#include <boost/next_prior.hpp>
#include <boost/lockfree/spsc_queue.hpp>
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

			Protocol::SetupResponse Setup(const Protocol::SetupRequest &setupRequest);
			void SendWithoutExpectingResponse(const Protocol::Request &request);
			std::future<Protocol::Response> SendExpectingResponse(const Protocol::Request &request);
			bool TryGetUnexpectedResponse(Protocol::Response &response);
		private:
			struct ResponseExpectation
			{
				uint16_t SequenceNumber;
				std::promise<Protocol::Response> Promise;

				ResponseExpectation(uint64_t sequenceNumber);
				ResponseExpectation(uint64_t sequenceNumber, std::promise<Protocol::Response> &&promise);
			};

			std::thread mThread;

			std::atomic_bool mRunning;
			int mFd;

			std::unique_ptr<Protocol::Channel> mChannel;

			Utils::Threadsafe::threadsafe_queue<ResponseExpectation> mExpectations;
			boost::lockfree::spsc_queue<Protocol::Response> mUnexpectedResponses;
			std::unordered_map<uint16_t, std::promise<Protocol::Response>> mInternalPromises;

			void HandleThread();
	};

	inline TrueServer::ResponseExpectation::ResponseExpectation(uint64_t sequenceNumber) :
		SequenceNumber(sequenceNumber % std::numeric_limits<decltype(SequenceNumber)>::max())
	{
	}

	inline TrueServer::ResponseExpectation::ResponseExpectation(uint64_t sequenceNumber, std::promise<Protocol::Response> &&promise) :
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
