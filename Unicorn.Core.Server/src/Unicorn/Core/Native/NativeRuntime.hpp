#ifndef Unicorn_Core_Native_NativeRuntime_hpp
#define Unicorn_Core_Native_NativeRuntime_hpp

#include <config.hpp>

#include <array>
#include <future>
#include <memory>
#include <thread>
#include <vector>
#include <queue>

#include <boost/lockfree/queue.hpp>
#include <boost/smart_ptr/shared_ptr.hpp>
#include <boost/thread/thread.hpp>
#include <boost/thread/tss.hpp>

#include <Unicorn/Utils/Text/utf.hpp>
#include <Unicorn/Utils/Threadsafe/threadsafe_queue.hpp>

#include "Unicorn/Core/Runtime.hpp"

namespace Unicorn
{
namespace Core
{
namespace Native
{
	namespace detail
	{
		class Channel;
	}

	class NativeRuntime :
		public Runtime
	{
		friend class detail::Channel;

		public:
			static const std::array<int, 3> ReservedFileDescriptors;

			NativeRuntime(Utils::Text::utf8 &&executablePath, std::vector<Utils::Text::utf8> &&args, std::vector<Utils::Text::utf8> &&environment);
			virtual ~NativeRuntime();
		private:
			using fd_t = int;

			static constexpr int SystemSocketFd = 3;
			static constexpr int ListenPseudoTid = -1;

			// TODO: NativeModule
			fd_t mExecutableFd;
			std::vector<Utils::Text::utf8> mArgs;
			std::vector<Utils::Text::utf8> mEnvironment;

			pid_t mPid;

			// The Socket is used to receive TIDs of new client threads and send FD rights to new pipes.
			std::thread mSocketThread;
			fd_t mSocketFd;

			Utils::Threadsafe::threadsafe_queue<std::promise<void>> mRemoteChannelRequests;
			boost::thread_specific_ptr<detail::Channel> mChannelPtr;
			std::queue<boost::thread> mLocalChannelThreads;

			virtual void HandleStart() override;
			virtual void HandleStop() override;

			void Run();
			void RunLocalThread(pid_t tid);
	};

	inline constexpr std::array<int, 3> NativeRuntime::ReservedFileDescriptors = {3, 4, 5};
}
}
}

#endif
