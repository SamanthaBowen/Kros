#ifndef Kros_Core_Runtimes_Native_detail_LinuxRuntime_hpp
#define Kros_Core_Runtimes_Native_detail_LinuxRuntime_hpp

#include <atomic>
#include <boost/signals2/connection.hpp>
#include <signal.h>

#include "Kros/Core/Runtimes/Runtime.hpp"

namespace Kros::Core::Native::detail
{
	class Channel;
	class SystemSocket;

	class LinuxRuntime :
		public Runtime
	{
		friend Channel;
		friend SystemSocket;

		public:
			static std::shared_ptr<LinuxRuntime> TryGetByPid(pid_t pid);

			~LinuxRuntime();
			
			virtual RuntimeState GetState() const override final;
			virtual std::shared_future<StopReason> GetStopReason() const override final;
			
			virtual void Resume() override final;
			virtual void ForcePause() override final;
			virtual void ForceStop() override final;
		protected:
			LinuxRuntime();
			void Initialize(pid_t preExecPid);

			virtual StopReason InterpretExitCode(int exitCode) const = 0;
		private:
			pid_t mPid;
			std::atomic<RuntimeState> mState;

			std::promise<StopReason> mStopReasonPromise;
			std::shared_future<StopReason> mStopReasonFuture;
			boost::signals2::scoped_connection mSignaledConnection;

			std::atomic_size_t mChannelCount;

			virtual std::shared_ptr<LinuxRuntime> CreateFromFork(pid_t pid) const = 0;

			void HandleChildSignal(const siginfo_t* info);
			void HandleChildExit(int exitCode);
			void HandleChildKilled(int signalNumber);
			void HandleChildStopped();
			void HandleChildContinued();
			void HandleChildCloned(int ptraceEvent, pid_t newPid);
			void HandleChildExec();

			Channel* AddChannel(int fd);
			void RemoveChannel(Channel* channel);
	};
}

#endif
