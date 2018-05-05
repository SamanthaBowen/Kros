#ifndef Unicorn_Aux_X11_Client_hpp
#define Unicorn_Aux_X11_Client_hpp

#include <atomic>
#include <memory>
#include <thread>

#include <boost/endian/conversion.hpp>

#include <Unicorn/Utils/Text/utf.hpp>

#include "TrueServer.hpp"
#include "Protocol/Channel.hpp"

namespace Unicorn
{
namespace Aux
{
namespace X11
{
	class Listener;
	class Server;

	class Client
	{
		friend class X11::Server;

		public:
			~Client();

			Server &GetServer();
			Protocol::Channel &GetClientChannel();
			Protocol::Channel &GetServerChannel();
			TrueServer &GetTrueServer();
		private:
			Server *mServer;
			TrueServer mTrueServer;
			std::thread mThread;

			std::atomic_bool mRunning;
			int mClientFd;

			std::unique_ptr<Protocol::Channel> mClientChannel;

			Client(Server *server, int fd);
			void HandleThread();
	};

	inline Protocol::Channel &Client::GetClientChannel()
	{
		return *mClientChannel;
	}

	inline Protocol::Channel &Client::GetServerChannel()
	{
		return mTrueServer.GetChannel();
	}

	inline TrueServer &Client::GetTrueServer()
	{
		return mTrueServer;
	}
}
}
}

#endif
