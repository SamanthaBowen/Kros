#ifndef Kros_Core_Runtimes_Native_detail_Channel_hpp
#define Kros_Core_Runtimes_Native_detail_Channel_hpp

#include <memory>
#include <thread>

namespace Kros::Core
{
	class Context;
}

namespace Kros::Core::Native::detail
{
	class LinuxRuntime;

	class Channel
	{
		friend LinuxRuntime;

		public:
			Channel(std::shared_ptr<LinuxRuntime> runtime, int fd);
			~Channel();
		private:
			LinuxRuntime* mRuntime;
			int mFd;
			std::thread mThread;

			Channel();

			void HandleThread(std::shared_ptr<LinuxRuntime> runtime, std::shared_ptr<Context> context);
	};
}

#endif
