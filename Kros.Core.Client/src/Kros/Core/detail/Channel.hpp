#ifndef Unicorn_Core_detail_Channel_hpp
#define Unicorn_Core_detail_Channel_hpp

#include "Unicorn/Core/Symbolic/SymbolicObject.hpp"
#include "Unicorn/Core/Symbolic/Expressions/Expression.hpp"

namespace Unicorn
{
namespace Core
{
namespace detail
{
	class LocalRuntime;

	class Channel
	{
		friend class detail::LocalRuntime;

		public:
			Channel();

			bool GetIsConnected() const;

			template <typename T>
			T RemoteEvaluate(const Symbolic::Expressions::Expression &expression);
		private:
			int mFromSysFd;
			int mToSysFd;

			void Touch();

			Symbolic::SymbolicObject RemoteEvaluateImpl(const Symbolic::Expressions::Expression &expression);
	};

	template <typename T>
	T Channel::RemoteEvaluate(const Symbolic::Expressions::Expression &expression)
	{
		return T(RemoteEvaluateImpl(expression));
	}
}
}
}

#endif
