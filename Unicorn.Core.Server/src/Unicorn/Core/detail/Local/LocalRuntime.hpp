#ifndef Unicorn_Core_detail_Local_LocalRuntime_hpp
#define Unicorn_Core_detail_Local_LocalRuntime_hpp

#include <config.hpp>

#include "Unicorn/Core/Runtime.hpp"

namespace Unicorn
{
namespace Core
{
	class System;

	namespace detail
	{
	namespace Local
	{
		class LocalRuntime :
			public Runtime
		{
			friend class Core::System;

			protected:
				virtual bool TryLocalEvaluateImpl(const Symbolic::Expressions::Expression &expression, Symbolic::SymbolicObject &result) override final;
			private:
				LocalRuntime() = default;
				virtual void HandleStart() override final;
				virtual void HandleStop() override final;
		};
	}
	}
}
}

#endif
