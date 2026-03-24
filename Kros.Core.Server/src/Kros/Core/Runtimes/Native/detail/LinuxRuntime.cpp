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

#include "LinuxRuntime.hpp"

#include <cstdint>
#include <cstdlib>
#include <exception>
#include <fstream>

#include <sys/ptrace.h>
#include <sys/wait.h>

#include <Kros/Utils/Posix/PosixError.hpp>

#include "Kros/Core/Domain.hpp"
#include "Kros/Core/detail/Signals.hpp"
#include "Kros/Core/Contexts/DelegatedEvaluation.hpp"

#include "Channel.hpp"
#include "GnuLinuxRuntimeManager.hpp"

using namespace std;
using namespace Kros::Utils::Posix;
using namespace Kros::Core;
using namespace Kros::Core::detail;
using namespace Kros::Core::Native::detail;

LinuxRuntime::LinuxRuntime(std::shared_ptr<GnuLinuxRuntimeManager> manager) :
	mManager(move(manager)),
	mState(RuntimeState::NotStarted),
	mStopReasonPromise(),
	mStopReasonFuture(mStopReasonPromise.get_future()),
	mIsPtraceControlled(false),
	mChannelCount(0)
{
	Signals::Ignore(SIGPIPE);
}

void LinuxRuntime::Initialize(pid_t preExecPid)
{
	mPid = preExecPid;

	// Wait for Pre-Exec/Post-Fork Pause
	siginfo_t preexecPauseSignal;
	check(waitid(P_PID, mPid, &preexecPauseSignal, WSTOPPED));
	ptrace(PTRACE_GETSIGINFO, mPid, nullptr, &preexecPauseSignal);

	// Configure Trace
	// TODO: Consider adding PTRACE_O_EXITKILL.
	if (mIsPtraceControlled)
		check(ptrace(PTRACE_SETOPTIONS, mPid, nullptr, PTRACE_O_TRACECLONE | PTRACE_O_TRACEFORK | PTRACE_O_TRACEVFORK | PTRACE_O_TRACEEXEC));

	// Setup child signaled event handler.
	mSignaledConnection =
		Signals::Override(SIGCHLD).connect
		(
			[this](int signal, siginfo_t* info, ucontext_t* ucontext)
			{
				if (mPid == info->si_pid)
					HandleChildSignal(info);
			}
		);

	// Resume from Pre-Exec/Post-Fork Pause
	if (mIsPtraceControlled)
		ptrace(PTRACE_CONT, mPid, 0, preexecPauseSignal.si_signo);
	else
		ptrace(PTRACE_DETACH, mPid, 0, preexecPauseSignal.si_signo);

	Resume();
}

LinuxRuntime::~LinuxRuntime()
{
	auto stopReason = mStopReasonFuture;
	
	if (stopReason.wait_for(chrono::seconds(0)) != future_status::ready)
	{
		stopReason.get();
		
		// TODO: Catch exceptions in destructor and log.
		//throw logic_error("Internal Kros Error: Runtime destroyed before stopped.");
	}
}

RuntimeState LinuxRuntime::GetState() const
{
	return mState;
}

shared_future<StopReason> LinuxRuntime::GetStopReason() const
{
	return mStopReasonFuture;
}

void LinuxRuntime::Resume()
{
	check(kill(mPid, SIGCONT));
}

void LinuxRuntime::ForcePause()
{
	check(kill(mPid, SIGSTOP));
}

void LinuxRuntime::ForceStop()
{
	check(kill(mPid, SIGKILL));
}

OpaqueProcFunc LinuxRuntime::CreateOpaqueProcFunc()
{
	return
		CreateProvidedOpaqueProcFunc
		(
			OpaqueProcFunc::SelfReferentialTag,
			[thisShared = static_pointer_cast<LinuxRuntime>(shared_from_this())](OpaqueProc procedure)
			{
				auto delegatedEvaluation = make_shared<DelegatedEvaluation>(Expressions::Invoke(Expressions::Literal(move(procedure))));
				thisShared->mEventQueue.QueueDelegatedEvaluation(delegatedEvaluation);
				return delegatedEvaluation->GetResult().get();
			}
		);
}

void LinuxRuntime::ReleaseProvidedOpaque(OpaqueStub stub)
{
	mEventQueue.QueueEventRuntimeProvidedOpaqueReleased(stub.GetId());
}

void LinuxRuntime::HandleChildExit(int exitCode)
{
	mSignaledConnection.disconnect();
	mState = RuntimeState::Stopped;

	mStopReasonPromise.set_value(InterpretExitCode(exitCode));

	cout << "Stopped by Exit " << exitCode << endl;
	mManager->ReleasePid(mPid);
}

void LinuxRuntime::HandleChildKilled(int signalNumber)
{
	mSignaledConnection.disconnect();
	mState = RuntimeState::Stopped;

	switch (signalNumber)
	{
		case SIGABRT:
			mStopReasonPromise.set_value(make_exception_ptr(exception()));
			cout << "Stopped by Abort" << endl;
			break;
		case SIGBUS:
			// TODO: InvalidMemory
			mStopReasonPromise.set_value(make_exception_ptr(exception()));
			cout << "Stopped by Invalid Memory" << endl;
			break;
		case SIGFPE:
			// TODO: invalidmath
			mStopReasonPromise.set_value(make_exception_ptr(logic_error("Invalid Math")));
			cout << "Stopped by Invalid Math" << endl;
			break;
		case SIGILL:
			// TODO: InvalidInstruction
			mStopReasonPromise.set_value(make_exception_ptr(logic_error("Invalid Instruction")));
			cout << "Stopped by Invalid Instruction" << endl;
			break;
		case SIGKILL:
			// TODO: Origin of ForceStop?
			mStopReasonPromise.set_value(ForceStopReason {});
			cout << "Force Stopped" << endl;
			break;
		case SIGSEGV:
			// TODO: InvalidMemoryAccess
			mStopReasonPromise.set_value(make_exception_ptr(logic_error("Invalid Memory Access")));
			cout << "Stopped by Invalid Memory Access" << endl;
			break;
		case SIGSYS:
			// TODO: InvalidSystemCall
			mStopReasonPromise.set_value(make_exception_ptr(logic_error("Invalid System Call")));
			cout << "Stopped by Invalid System Call" << endl;
			break;
		case SIGPIPE:
			// TODO: IoError?
			mStopReasonPromise.set_value(make_exception_ptr(exception()));
			cout << "Stopped by Broken Pipe" << endl;
			break;
		case SIGALRM:
		case SIGCHLD:
		case SIGCONT:
		case SIGIO:
		case SIGSTOP:
		case SIGTSTP:
		case SIGVTALRM:
		case SIGWINCH:
			// TODO: unexpectederror?
			mStopReasonPromise.set_value(make_exception_ptr(exception()));
			cout << "Stopped by Signal " << signalNumber << endl;
			break;
		// TODO: case SIGEMT:
		// TODO: case SIGHUP:
		// TODO: case SIGINT:
		// TODO: case SIGLOST:
		// TODO: case SIGPIPE:
		// TODO: case SIGPROF:
		// TODO: case SIGPWR:
		// TODO: case SIGQUIT:
		// TODO: case SIGSTKFLT:
		// TODO: case SIGTERM:
		// TODO: case SIGTRAP:
		// TODO: case SIGTTIN:
		// TODO: case SIGTTOU:
		// TODO: case SIGURG:
		// TODO: case SIGUSR1:
		// TODO: case SIGUSR2:
		// TODO: case SIGXCPU:
		// TODO: case SIGXFSZ:
		// TODO: case SIGWINCH:
		default:
			// TODO: unexpectederror?
			mStopReasonPromise.set_value(make_exception_ptr(exception()));
			cout << "Stopped by Signal " << signalNumber << endl;
			break;
	}

	mManager->ReleasePid(mPid);
}

void LinuxRuntime::HandleChildStopped()
{
	mState = RuntimeState::Paused;
	cout << "Paused" << endl;
}

void LinuxRuntime::HandleChildContinued()
{
	mState = RuntimeState::Running;
	cout << "Resumed" << endl;
}

namespace
{
	bool starts_with(string_view str, string_view prefix)
	{
		str = str.substr(prefix.length());
		return equal(str.begin(), str.end(), prefix.begin(), prefix.end());
	}
}

optional<string> ParseProcStatus(pid_t pid, string_view fieldName)
{
	ifstream statusFs("/proc/" + to_string(pid) + "/status");

	while (statusFs.good())
	{
		string line;
		getline(statusFs, line);

		// TODO: Switch to string_view.starts_with when we switch to C++20.
		if (starts_with(line, fieldName))
		{
			string_view view(line.data(), line.size());

			// Skip field name, colon, and tab.
			view = view.substr(fieldName.size() + 2);
			return string(view);
		}
	}

	return nullopt;
}

void LinuxRuntime::HandleChildCloned(int ptraceEvent, pid_t newPid)
{
	bool forkedNewTgid = false;

	switch (ptraceEvent)
	{
		case PTRACE_EVENT_CLONE:
			cout << "Cloned to " << newPid << endl;

			forkedNewTgid = (mPid != stoi(ParseProcStatus(newPid, "Tgid").value()));
			break;
		case PTRACE_EVENT_VFORK:
			cout << "V Fork to " << newPid << endl;
			forkedNewTgid = true;
			break;
		case PTRACE_EVENT_FORK:
			cout << "Fork to " << newPid << endl;
			forkedNewTgid = true;
			break;
	}

	// TODO: How to store forked runtime, in App Instance?
}

void LinuxRuntime::HandleChildExec()
{
	cout << "Exec" << endl;
}

void LinuxRuntime::HandleChildSignal(const siginfo_t* info)
{
	switch (info->si_code)
	{
		case CLD_EXITED:
			HandleChildExit(info->si_status);
			break;
		case CLD_KILLED:
		case CLD_DUMPED:
			// TODO: Handle core file if produced.
			HandleChildKilled(info->si_status);
			break;
		case CLD_TRAPPED:
			if (mIsPtraceControlled)
			{
				siginfo_t trappedSignal;
				ptrace(PTRACE_GETSIGINFO, mPid, nullptr, &trappedSignal);

				switch (trappedSignal.si_signo)
				{
					case SIGTRAP:
					{
						// TODO: Trap
						// TODO: mState?

						int status;
						waitpid(mPid, &status, 0);

						const int event = (status >> 16);

						switch (event)
						{
							case PTRACE_EVENT_FORK:
							case PTRACE_EVENT_VFORK:
							case PTRACE_EVENT_CLONE:
								pid_t newPid;
								check(ptrace(PTRACE_GETEVENTMSG, nullptr, &newPid));
								HandleChildCloned(event, newPid);
								break;
							case PTRACE_EVENT_EXEC:
								HandleChildExec();
								break;
							case PTRACE_EVENT_VFORK_DONE:
								// TODO: Handle?
								cout << "VFork Done" << endl;
								break;
							case PTRACE_EVENT_SECCOMP:
							case PTRACE_EVENT_STOP:
								// TODO: Handle?
								cout << "Unhandled Ptrace Event" << endl;
								break;
							case PTRACE_EVENT_EXIT:
								throw std::logic_error("This Ptrace event was not supposed to be traced.");
								break;
							default:
								cout << "Unexpected Trap" << endl;
						}

						ptrace(PTRACE_CONT, mPid, 0, 0);
					}
						break;
					default:
						ptrace(PTRACE_CONT, mPid, 0, trappedSignal.si_signo);
						break;
				}
			}
			break;
		case CLD_STOPPED:
			HandleChildStopped();
			break;
		case CLD_CONTINUED:
			HandleChildContinued();
			break;
	}
}

Channel* LinuxRuntime::AddChannel(int fd)
{
	// TODO: Get and use channel quota.

	++mChannelCount;

	// Channel will call RemoveChannel as needed.
	return new Channel(static_pointer_cast<LinuxRuntime>(shared_from_this()), fd);
}

void LinuxRuntime::RemoveChannel(Channel* channel)
{
	--mChannelCount;
	delete channel;
}
