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
			TrueServer &GetTrueServer();

			boost::endian::order GetEndian() const;

			void SendResponse(const Protocol::Response &response);
		private:
			Server *mServer;
			TrueServer mTrueServer;
			std::thread mThread;

			std::atomic_bool mRunning;
			int mClientFd;

			std::unique_ptr<Protocol::Channel> mChannel;

			boost::endian::order mEndian;
			uint64_t mRequestSequenceNumber;

			Client(Server *server, int fd);
			void HandleThread();

			std::unique_ptr<Protocol::SetupRequest> ReceiveSetupRequest();
			void SendSetupResponse(const Protocol::SetupResponse &setupResponse);
			std::unique_ptr<Protocol::Request> TryReceiveRequest();
	};

	inline Protocol::Channel &Client::GetClientChannel()
	{
		return *mChannel;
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
}
}

#endif
