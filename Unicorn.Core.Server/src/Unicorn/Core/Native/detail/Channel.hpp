#ifndef Unicorn_Core_Native_detail_Channel_hpp
#define Unicorn_Core_Native_detail_Channel_hpp

#include <config.hpp>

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
				virtual ~Channel();

				Channel(NativeRuntime *runtime, pid_t tid);
			protected:
				Channel(Channel &&other);
			private:
				NativeRuntime *mRuntime;
				pid_t mTid;
				int mFromRtFd;
				int mToRtFd;
		};
	}
}
}
}

#endif
