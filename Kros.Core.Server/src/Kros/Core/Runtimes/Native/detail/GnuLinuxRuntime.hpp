#ifndef Kros_Core_Runtimes_Native_detail_GnuLinuxRuntime_hpp
#define Kros_Core_Runtimes_Native_detail_GnuLinuxRuntime_hpp

#include <atomic>
#include <boost/signals2/connection.hpp>
#include <signal.h>

#include "LinuxRuntime.hpp"

namespace Kros::Core::Native
{
	struct GnuLinuxRuntimeSetup;
}

namespace Kros::Core::Native::detail
{
	class GnuLinuxRuntimeManager;

	class GnuLinuxRuntime :
		public LinuxRuntime
	{
		friend GnuLinuxRuntimeManager;

		public:
			static std::shared_ptr<GnuLinuxRuntime> Create(GnuLinuxRuntimeSetup setup);
		protected:
			virtual StopReason InterpretExitCode(int exitCode) const override final;
		private:
			GnuLinuxRuntime(std::shared_ptr<GnuLinuxRuntimeManager> manager);

			virtual std::shared_ptr<LinuxRuntime> CreateFromFork(pid_t pid) override;
	};
}

#endif
