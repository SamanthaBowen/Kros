#ifndef Unicorn_Aux_X11_TrueServer_hpp
#define Unicorn_Aux_X11_TrueServer_hpp

#include <atomic>
#include <memory>
#include <thread>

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
	}

	class TrueServer
	{
		friend class X11::Client;

		public:
			TrueServer();
			~TrueServer();

			Protocol::Channel &GetChannel();

			Protocol::SetupResponse Setup(const Protocol::SetupRequest &setupRequest);
			// TODO: std::future<Response> SendExpectingResponse(const Request &request);
			// TODO: bool TryGetUnexpectedResponse(Response &response);
		private:
			std::thread mThread;

			std::atomic_bool mRunning;
			int mFd;

			std::unique_ptr<Protocol::Channel> mChannel;

			void HandleThread();
	};

	inline Protocol::Channel &TrueServer::GetChannel()
	{
		return *mChannel;
	}
}
}
}

#endif
