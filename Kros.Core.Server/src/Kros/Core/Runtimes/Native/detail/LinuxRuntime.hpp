/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#ifndef Kros_Core_Runtimes_Native_detail_LinuxRuntime_hpp
#define Kros_Core_Runtimes_Native_detail_LinuxRuntime_hpp

#include <atomic>
#include <boost/signals2/connection.hpp>
#include <signal.h>

#include "Kros/Core/Runtimes/Runtime.hpp"

#include "EventQueue.hpp"

namespace Kros::Core::Native::detail
{
	class Channel;
	class SystemSocket;
	class GnuLinuxRuntimeManager;

	class LinuxRuntime :
		public Runtime
	{
		friend Channel;
		friend SystemSocket;
		friend GnuLinuxRuntimeManager;

		public:
			~LinuxRuntime();
			
			virtual RuntimeState GetState() const override final;
			virtual std::shared_future<StopReason> GetStopReason() const override final;
			
			virtual void Resume() override final;
			virtual void ForcePause() override final;
			virtual void ForceStop() override final;
		protected:
			LinuxRuntime(std::shared_ptr<GnuLinuxRuntimeManager> manager);
			void Initialize(pid_t preExecPid);

			std::shared_ptr<GnuLinuxRuntimeManager> GetManager();

			virtual StopReason InterpretExitCode(int exitCode) const = 0;
		private:
			std::shared_ptr<GnuLinuxRuntimeManager> mManager;
			pid_t mPid;
			std::atomic<RuntimeState> mState;
			bool mIsPtraceControlled;

			std::promise<StopReason> mStopReasonPromise;
			std::shared_future<StopReason> mStopReasonFuture;
			boost::signals2::scoped_connection mSignaledConnection;

			std::atomic_size_t mChannelCount;
			EventQueue mEventQueue;

			OpaqueProcFunc CreateOpaqueProcFunc();
			virtual void ReleaseProvidedOpaque(OpaqueStub stub) override final;

			virtual std::shared_ptr<LinuxRuntime> CreateFromFork(pid_t pid) = 0;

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

	inline std::shared_ptr<GnuLinuxRuntimeManager> LinuxRuntime::GetManager()
	{
		return mManager;
	}
}

#endif
