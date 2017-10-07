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
			T Evaluate(const Symbolic::Expressions::Expression &expression)
			{
				return T(EvaluateInternal(expression));
			}
		private:
			int mFromSysFd;
			int mToSysFd;

			void Touch();

			Symbolic::SymbolicObject EvaluateInternal(const Symbolic::Expressions::Expression &expression);
	};
}
}
}

#endif
