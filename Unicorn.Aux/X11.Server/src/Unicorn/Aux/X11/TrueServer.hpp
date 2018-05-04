#ifndef Unicorn_Aux_X11_TrueServer_hpp
#define Unicorn_Aux_X11_TrueServer_hpp

namespace Unicorn
{
namespace Aux
{
namespace X11
{
	class TrueServer
	{
		friend class X11::Server;

		public:
			~TrueServer();

			Protocol::Channel &GetChannel();

			// TODO: SetupResult Setup(const SetupRequest &setupRequest);
			// TODO: std::future<Response> SendExpectingResponse(const Request &request);
			// TODO: bool TryGetUnexpectedResponse(Response &response);
		private:
			std::thread mThread;

			std::atomic_bool mRunning;
			int mFd;

			std::unique_ptr<Protocol::Channel> mChannel;

			void HandleThread();
	};

	inline Protocol::Channel &Client::GetChannel()
	{
		return *mChannel;
	}
}
}
}

#endif
