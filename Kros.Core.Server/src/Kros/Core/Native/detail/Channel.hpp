#ifndef Kros_Core_Native_detail_Channel_hpp
#define Kros_Core_Native_detail_Channel_hpp

#include <config.hpp>

#include <sys/types.h>

#include "Kros/Core/Symbolic/SymbolicObject.hpp"
#include "Kros/Core/Symbolic/Expressions/Expression.hpp"

namespace Kros
{
namespace Core
{
namespace Native
{
	class NativeRuntime;

	namespace detail
	{
		class Channel
		{
			friend class Native::NativeRuntime;

			public:
				Channel(const Channel &other) = delete;
				Channel(Channel &&other);
				Channel(NativeRuntime *runtime, pid_t tid);
				~Channel();

				bool GetIsConnected() const;

				template <typename T>
				T LocalEvaluate(const Symbolic::Expressions::Expression &expression);
			private:
				NativeRuntime *mRuntime;
				pid_t mTid;
				int mFromRtFd;
				int mToRtFd;

				Symbolic::SymbolicObject LocalEvaluateImpl(const Symbolic::Expressions::Expression &expression);
				void RemoteEvaluateImpl(const Symbolic::Expressions::Expression &expression);
				void ListenOne();
		};

		template <typename T>
		T Channel::LocalEvaluate(const Symbolic::Expressions::Expression &expression)
		{
			return T(LocalEvaluateImpl(expression));
		}
	}
}
}
}

#endif
