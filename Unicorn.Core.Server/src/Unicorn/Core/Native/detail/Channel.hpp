#ifndef Unicorn_Core_Native_detail_Channel_hpp
#define Unicorn_Core_Native_detail_Channel_hpp

#include <boost/thread/thread.hpp>

namespace Unicorn
{
namespace Core
{
namespace Native
{
	class NativeRuntime;

	namespace detail
	{
		class Channel
		{
			friend class Native::NativeRuntime;

			public:
				Channel(const Channel &other) = delete;
				Channel(Channel &&other) = default;
				~Channel();

				Channel(int runtimeFromSystemFd, int runtimeToSystsemFd);
			private:
				int mFromRtFd;
				int mToRtFd;
				boost::thread mThread;

				void Run();
		};
	}
}
}
}

#endif
