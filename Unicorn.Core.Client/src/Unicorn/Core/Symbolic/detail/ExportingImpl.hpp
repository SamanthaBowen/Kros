#ifndef Unicorn_Core_Symbolic_ExportingImpl_hpp
#define Unicorn_Core_Symbolic_ExportingImpl_hpp

#include "Unicorn/Core/Symbolic/Function.hpp"
#include "Unicorn/Core/Symbolic/detail/LocalFunctionImpl.hpp"

namespace Unicorn
{
namespace Core
{
namespace Symbolic
{
namespace Exporting
{
namespace detail
{
	template <typename Return>
	SymbolicObject SymbolizeCurry(const std::function<Return()> &func)
	{
		return func();
	}

	template <typename Return, typename Arg>
	SymbolicObject SymbolizeCurry(std::function<Return(Arg)> func)
	{
		std::shared_ptr<Symbolic::detail::LocalFunctionImpl> funcImpl(new Symbolic::detail::LocalFunctionImpl(func));

		return
			Function
			(
				[func=std::move(func)](SymbolicObject &&arg)
				{
					return SymbolicObject(func(std::move(arg).Get<Arg>()));
				}
			);
	}

	template <typename Return, typename Arg0, typename Arg1, typename... ArgsRemaining>
	Function SymbolizeCurry(std::function<Return(Arg0, Arg1, ArgsRemaining...)> func)
	{
		std::unique_ptr<std::unordered_map<Arg0, Function>> nextFunctions =
			std::unique_ptr(new std::unordered_map<Arg0, Function>());

		return
			Function
			(
				[func=std::move(func), nextFunctions=std::move(nextFunctions)](Arg0 arg0)
				{
					if (!nextFunctions->count(arg0))
						nextFunctions->emplace
						(
							arg0,
							SymbolizeCurry
							(
								[func, arg0](Arg1 arg1, ArgsRemaining... argsRemaining)
								{
									return func(arg0, arg1, argsRemaining...);
								}
							)
						);

					return nextFunctions->at(arg0);
				}
			);
	}
}
}
}
}
}

#endif
