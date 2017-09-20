#ifndef Unicorn_Core_Native_detail_Channel_hpp
#define Unicorn_Core_Native_detail_Channel_hpp

#include <config.hpp>

#include <memory>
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
				Channel(Channel &&other);
				~Channel();

				Channel(NativeRuntime *runtime, pid_t tid);
			private:
				NativeRuntime *mRuntime;
				pid_t mTid;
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
