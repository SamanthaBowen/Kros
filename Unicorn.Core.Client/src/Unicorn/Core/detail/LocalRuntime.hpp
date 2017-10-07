#ifndef Unicorn_Core_detail_LocalRuntime_hpp
#define Unicorn_Core_detail_LocalRuntime_hpp

#include <memory>
#include <mutex>
#include <thread>
#include <queue>

#include <boost/thread/thread.hpp>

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
			friend class Core::Runtime;
			friend class Core::detail::Channel;

			private:
				static constexpr int SystemSocketFd = 3;
				static constexpr int ListenPseudoTid = -1;

				// Defined in Runtime.cpp
				static const std::shared_ptr<LocalRuntime> sRuntime;

				static thread_local Channel tChannel;

				std::mutex mSystemSocketMutex;
				std::queue<boost::thread> mRemoteThreads;

				// Make sure this is declared last, since the function it runs assumes the LocalRuntime is full initialized.
				std::thread mSystemSocketThread;

				LocalRuntime();

				void RunSystemSocketThread();
				void RunRemoteThread();
		};
	}
}
}

#endif
