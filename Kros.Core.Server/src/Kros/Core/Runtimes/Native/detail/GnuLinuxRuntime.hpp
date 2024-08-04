#ifndef Kros_Core_Runtimes_Native_detail_GnuLinuxRuntime_hpp
#define Kros_Core_Runtimes_Native_detail_GnuLinuxRuntime_hpp

#include <atomic>
#include <boost/signals2/connection.hpp>
#include <signal.h>

#include "LinuxRuntime.hpp"
#include "SystemSocket.hpp"

namespace Kros::Core::Native::detail
{
	struct GnuLinuxRuntimeSetup;

	class GnuLinuxRuntime :
		public LinuxRuntime
	{
		public:
			static std::shared_ptr<GnuLinuxRuntime> Create(GnuLinuxRuntimeSetup setup);
		protected:
			virtual StopReason InterpretExitCode(int exitCode) const override final;
		private:
			std::shared_ptr<SystemSocket> mSystemSocket;

			GnuLinuxRuntime();
			GnuLinuxRuntime(std::shared_ptr<SystemSocket> systemSocket);

			virtual std::shared_ptr<LinuxRuntime> CreateFromFork(pid_t pid) const override;
			void Initialize(GnuLinuxRuntimeSetup&& setup);
	};
}

#endif
