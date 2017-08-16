#ifndef Unicorn_Core_detail_LocalRuntime_hpp
#define Unicorn_Core_detail_LocalRuntime_hpp

#include <mutex>

#include "Channel.hpp"
#include "Unicorn/Core/Runtime.hpp"

namespace Unicorn
{
namespace Core
{
	namespace detail
	{
		class Channel;

		class LocalRuntime :
			public Runtime
		{
			friend class Channel;

			// HACK: This is supposed to be private.
			public:
				static constexpr int SystemSocketFd = 3;

				static thread_local Channel tChannel;

				std::mutex mSystemSocketMutex;
		};
	}
}
}

#endif
