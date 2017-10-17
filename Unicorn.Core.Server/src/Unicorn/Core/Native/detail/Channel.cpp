#include "Channel.hpp"

#include <boost/iostreams/device/file_descriptor.hpp>
#include <boost/iostreams/stream.hpp>

#include <fcntl.h>
#include <poll.h>
#include <sys/socket.h>
#include <sys/wait.h>
#include <unistd.h>

extern "C"
{
	#include <ancillary.h>
}

#include <Unicorn/Utils/Posix/PosixError.hpp>

#include "Unicorn/Core/ContextScope.hpp"
#include "Unicorn/Core/RemoteCall.hpp"
#include "Unicorn/Core/Native/NativeRuntime.hpp"
#include "Unicorn/Core/Symbolic/Codecs/ExpressionCodec.hpp"
#include "Unicorn/Core/Symbolic/Codecs/ObjectCodec.hpp"
#include "Unicorn/Core/Symbolic/Codecs/RemoteObjectCodec.hpp"
#include "Unicorn/Core/Symbolic/Exceptions/BadEvaluation.hpp"
#include "Unicorn/Core/Symbolic/Expressions/Expressions.hpp"

using namespace std;

using namespace boost::iostreams;
using boost::thread;

using namespace Unicorn::Utils::Posix;

using namespace Unicorn::Core;
using namespace Unicorn::Core::Native;
using namespace Unicorn::Core::Native::detail;
using namespace Unicorn::Core::Symbolic;
using namespace Unicorn::Core::Symbolic::Codecs;
using namespace Unicorn::Core::Symbolic::Expressions;

Channel::Channel(NativeRuntime *runtime, pid_t tid) :
	mRuntime(runtime),
	mTid(tid)
{
	int sysToRt[2];
	int rtToSys[2];

	try
	{
		check(pipe2(sysToRt, O_CLOEXEC));
		check(pipe2(rtToSys, O_CLOEXEC));
	}
	catch (PosixError &ex)
	{
		cout << "Error Creating Channel: " << ex.what() << endl;
		throw;
	}

	int runtimeSocket = runtime->mSocketFd;

	auto fromSysFd = sysToRt[0];
	auto toSysFd = rtToSys[1];
	mFromRtFd = rtToSys[0];
	mToRtFd = sysToRt[1];

	try
	{
		int fdsSend[2] = { fromSysFd, toSysFd };
		check(ancil_send_fds(runtimeSocket, fdsSend, 2));
	}
	catch (PosixError &ex)
	{
		cout << "Error Sending Channel to Client: " << ex.what() << endl;
		throw;
	}

	close(fromSysFd);
	close(toSysFd);
}

Channel::Channel(Channel &&other) :
	mRuntime(exchange(other.mRuntime, nullptr)),
	mTid(other.mTid),
	mFromRtFd(exchange(other.mFromRtFd, -1)),
	mToRtFd(exchange(other.mToRtFd, -1))
{
}

Channel::~Channel()
{
	if (mFromRtFd >= 0)
		close(mFromRtFd);

	if (mToRtFd >= 0)
		close(mToRtFd);
}

bool Channel::GetIsConnected() const
{
	pollfd pollInfo;
	pollInfo.fd = mToRtFd;
	pollInfo.events = POLLERR;

	check(poll(&pollInfo, 1, 0));

	return !(pollInfo.revents & POLLERR);
}

namespace
{
	template <typename Stream>
	Stream &operator>>(Stream &stream, Symbol &out)
	{
		// If SymbolCodec accepted a Context, we would pass the current one anyway.
		out = SymbolCodec().Read<Symbol>(stream);
		return stream;
	}

	template <typename Stream>
	Stream &operator<<(Stream &stream, const Symbol &in)
	{
		// If SymbolCodec accepted a Context, we would pass the current one anyway.
		auto codec = SymbolCodec();
		codec.Write(in, stream);
		return stream;
	}

	template <typename Stream>
	Stream &operator>>(Stream &stream, SymbolicObject &out)
	{
		// If ObjectCodec accepted a Context, we would pass the current one anyway.
		out = ObjectCodec().Read<SymbolicObject>(stream);
		return stream;
	}

	template <typename Stream>
	Stream &operator<<(Stream &stream, const SymbolicObject &in)
	{
		// If ObjectCodec accepted a Context, we would pass the current one anyway.
		auto codec = ObjectCodec();
		codec.Write(in, stream);
		return stream;
	}
}

SymbolicObject Channel::LocalEvaluateImpl(const Expression &expression)
{
	ContextScope scope(make_shared<RemoteCall>(mRuntime->shared_from_this(), Context::GetCurrent()));

	// TODO: These streams need to be replaced.
	stream<file_descriptor_sink> toRuntime(file_descriptor_sink(mToRtFd, file_descriptor_flags::never_close_handle));
	stream<file_descriptor_source> fromRuntime(file_descriptor_source(mFromRtFd, file_descriptor_flags::never_close_handle));

	// If ExpressionCodec accepted a Context, we would pass the current one anyway.
	auto expressionCodec = ExpressionCodec();

	expressionCodec.Write(expression, toRuntime);
	flush(toRuntime);

	while (true)
	{
		shared_ptr<Expression> result = expressionCodec.Read<shared_ptr<Expression>>(fromRuntime);

		switch (result->GetType())
		{
			case Expression::ExpressionType::Return:
			{
				auto &returnValueExpr = static_pointer_cast<Return>(result)->GetValue();

				if (returnValueExpr->GetType() == Expression::ExpressionType::Literal)
					return static_pointer_cast<const Literal>(returnValueExpr)->GetValue<SymbolicObject>();
				else
					throw BadEvaluation("Return value expression must be a literal.");
			}
				break;
			case Expression::ExpressionType::Throw:
			{
				auto &exceptionExpr = static_pointer_cast<const Throw>(result)->GetException();

				if (exceptionExpr->GetType() == Expression::ExpressionType::Literal)
				{
					// TODO: throw static_pointer_cast<const Literal>(exceptionExpr)->GetValue<const std::exception &>();
					throw logic_error("Internal Unicorn Error: Throwing not yet supported.");
				}
				else
					throw BadEvaluation("Throw value expression must be a literal.");
			}
				break;
			default:
				RemoteEvaluateImpl(expression);
				break;
		}
	}
}

void Channel::RemoteEvaluateImpl(const Symbolic::Expressions::Expression &expression)
{
	try
	{
		SymbolicObject result = CurrentContext::EvaluateImpl(expression);

		// TODO: Write Return(result).
	}
	catch (exception &ex)
	{
		// TODO: Allow SymbolicObject to hold arbitrary objects.
		// TODO: SymbolicObject exSymbolic = ex;

		// TODO: Write Throw(exSymbolic).
	}
}
