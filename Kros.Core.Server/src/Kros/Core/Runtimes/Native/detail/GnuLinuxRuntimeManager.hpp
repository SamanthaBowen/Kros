#ifndef Kros_Core_Runtimes_Native_detail_GnuLinuxRuntimeManager_hpp
#define Kros_Core_Runtimes_Native_detail_GnuLinuxRuntimeManager_hpp

#include <atomic>
#include <memory>

#include <boost/signals2/connection.hpp>
#include <signal.h>

#include "GnuLinuxRuntime.hpp"
#include "SystemSocket.hpp"

namespace Kros::Core::Native::detail
{
	class GnuLinuxRuntimeManager :
		public std::enable_shared_from_this<GnuLinuxRuntimeManager>
	{
		friend SystemSocket;
		friend LinuxRuntime;

		public:
			static std::shared_ptr<GnuLinuxRuntimeManager> GetInstance();

			std::shared_ptr<GnuLinuxRuntime> Create(GnuLinuxRuntimeSetup setup);
		private:
			std::unordered_map<pid_t, std::weak_ptr<LinuxRuntime>> mRuntimesById;
			SystemSocket mSystemSocket;

			GnuLinuxRuntimeManager();

			std::shared_ptr<LinuxRuntime> TryGetByPid(pid_t pid);
			void ReleasePid(pid_t pid);
	};
}

#endif
