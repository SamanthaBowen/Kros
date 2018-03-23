#ifndef Unicorn_Aux_X11_Client_hpp
#define Unicorn_Aux_X11_Client_hpp

#include <atomic>
#include <thread>
#include <boost/endian/conversion.hpp>
#include <Unicorn/Utils/Text/utf.hpp>

namespace Unicorn
{
namespace Aux
{
namespace X11
{
	class Listener;

	class Client
	{
		friend class X11::Listener;

		public:
			~Client();
		private:
			std::thread mThread;

			std::atomic_bool mRunning;
			int mClientFd;
			int mServerFd;

			boost::endian::order mByteOrder;

			Client(int fd);
			void HandleThread();
	};
}
}
}

#endif
