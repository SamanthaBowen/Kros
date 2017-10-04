#ifndef Unicorn_Core_Native_detail_LocalChannel_hpp
#define Unicorn_Core_Native_detail_LocalChannel_hpp

#include <config.hpp>

#include <memory>
#include <boost/thread/thread.hpp>

#include "Channel.hpp"

namespace Unicorn
{
namespace Core
{
namespace Native
{
	class NativeRuntime;

	namespace detail
	{
		class LocalChannel :
			public Channel
		{
			friend class Native::NativeRuntime;

			public:
				LocalChannel(const LocalChannel &other) = delete;
				LocalChannel(LocalChannel &&other);
				virtual ~LocalChannel() = default;

				LocalChannel(NativeRuntime *runtime, pid_t tid);
			private:
				boost::thread mThread;

				void Run();
		};
	}
}
}
}

#endif
