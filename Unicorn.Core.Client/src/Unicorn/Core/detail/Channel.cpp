#include "Channel.hpp"

#include <cassert>

#include <boost/iostreams/device/file_descriptor.hpp>
#include <boost/iostreams/stream.hpp>

#include <fcntl.h>
#include <poll.h>
#include <sys/socket.h>
#include <sys/syscall.h>
#include <sys/types.h>
#include <unistd.h>

#include <cstring>
#include <cerrno>

extern "C"
{
	#include <ancillary.h>
}

#include <Unicorn/Utils/Posix/PosixError.hpp>

#include "LocalRuntime.hpp"
#include "Unicorn/Core/Context.hpp"
#include "Unicorn/Core/Runtime.hpp"
#include "Unicorn/Core/Symbolic/Codecs/ExpressionCodec.hpp"
#include "Unicorn/Core/Symbolic/Codecs/RemoteObjectCodec.hpp"
#include "Unicorn/Core/Symbolic/Exceptions/BadEvaluation.hpp"
#include "Unicorn/Core/Symbolic/Expressions/Expressions.hpp"

#include <iostream>

using namespace std;
using namespace boost::iostreams;

using namespace Unicorn::Utils::Posix;

using namespace Unicorn::Core::detail;
using namespace Unicorn::Core::Symbolic;
using namespace Unicorn::Core::Symbolic::Codecs;
using namespace Unicorn::Core::Symbolic::Expressions;

static inline pid_t gettid()
{
	return syscall(SYS_gettid);
}

Channel::Channel()
{
	const auto &runtime = static_pointer_cast<LocalRuntime>(Runtime::GetCurrent());
	scoped_lock lock { runtime->mSystemSocketMutex };

	pid_t tid = gettid();
	check(send(runtime->SystemSocketFd, &tid, sizeof(tid), 0));

	int fdsReceive[2];
	check(ancil_recv_fds(runtime->SystemSocketFd, fdsReceive, 2) < 0);

	mFromSysFd = fdsReceive[0];
	mToSysFd = fdsReceive[1];
}

bool Channel::GetIsConnected() const
{
	pollfd pollInfo;
	pollInfo.fd = mToSysFd;
	pollInfo.events = POLLERR;

	check(poll(&pollInfo, 1, 0));

	return !(pollInfo.revents & POLLERR);
}

void Channel::Touch()
{
}

SymbolicObject Channel::RemoteEvaluateImpl(const Expression &expression)
{
	// TODO: Enter RemoteEvaluation Context.

	stream<file_descriptor_sink> toSystem(file_descriptor_sink(mToSysFd, file_descriptor_flags::never_close_handle));
	stream<file_descriptor_source> fromSystem(file_descriptor_source(mFromSysFd, file_descriptor_flags::never_close_handle));

	// If ExpressionCodec accepted a context, we would pass the current context anyway.
	auto expressionCodec = ExpressionCodec();

	expressionCodec.Write(expression, toSystem);
	flush(toSystem);
	shared_ptr<Expression> result = expressionCodec.Read<shared_ptr<Expression>>(fromSystem);

	switch (result->GetType())
	{
		case Expression::ExpressionType::Return:
		{
			auto &returnValueExpr = static_pointer_cast<Return>(result)->GetValue();

			if (returnValueExpr->GetType() == Expression::ExpressionType::Literal)
				return static_pointer_cast<const Literal>(returnValueExpr)->GetValue<SymbolicObject>();
			else
				throw std::logic_error("Internal Unicorn Error: Unicorn Core incorrectly gave a non-literal return value.");
		}
			break;
		case Expression::ExpressionType::Throw:
		{
			// TODO: auto &exceptionExpr = static_pointer_cast<const Throw>(result)->GetException();

			// TODO: Evaluate exceptionExpr.

			throw std::logic_error("Internal Unicorn Error: Throws not yet implemented.");
		}
			break;
		default:
			throw std::logic_error("Internal Unicorn Error: Unicorn Core incorrectly gave neither a Return nor a Throw.");
	}
}
