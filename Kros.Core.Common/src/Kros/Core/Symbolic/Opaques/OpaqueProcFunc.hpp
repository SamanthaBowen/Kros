#ifndef Kros_Core_Symbolic_Opaques_OpaqueProcFunc_hpp
#define Kros_Core_Symbolic_Opaques_OpaqueProcFunc_hpp

#include <functional>

#include <Kros/Utils/Casts.hpp>

#include "Kros/Core/Symbolic/Void.hpp"
#include "Kros/Core/Symbolic/Object.hpp"
#include "Kros/Core/Symbolic/Opaques/detail/OpaqueClass.hpp"

#include "detail/OpaqueProcFunc.hpp"

namespace Kros::Core
{
	template <typename R, typename Arg>
	OpaqueProcFunc::OpaqueProcFunc(std::function<R (Arg)> implementation) :
		OpaqueProcFunc
		(
			[implementation] (const Object& arg) -> Object
			{
				if constexpr (std::is_same_v<R, void>)
					return implementation((Arg)arg), Void();
				else
					return (Object)(implementation((Arg)arg));
			}
		)
	{
	}

	template <typename R, typename Arg>
	OpaqueProcFunc::OpaqueProcFunc(R (*implementation)(Arg)) :
		OpaqueProcFunc
		(
			[implementation] (const Object& arg) -> Object
			{
				if constexpr (std::is_same_v<R, void>)
					return implementation((Arg)arg), Void();
				else
					return (Object)(implementation((Arg)arg));
			}
		)
	{
	}

	template <typename R, typename This>
	OpaqueProcFunc::OpaqueProcFunc(R (This::*implementation)()) :
		OpaqueProcFunc
		(
			[implementation] (const Object& arg) -> Object
			{
				if constexpr (std::is_same_v<R, void>)
					return std::invoke(implementation, static_cast<This&>(arg)), Void();
				else
					return std::invoke(implementation, static_cast<This&>(arg));
			}
		)
	{
	}

	template <typename R, typename This>
	OpaqueProcFunc::OpaqueProcFunc(R (This::*implementation)() const) :
		OpaqueProcFunc
		(
			[implementation] (const Object& arg) -> Object
			{
				if constexpr (std::is_same_v<R, void>)
					return std::invoke(implementation, Utils::temp_static_cast<This>(arg)), Void();
				else
					return std::invoke(implementation, Utils::temp_static_cast<This>(arg));
			}
		)
	{
	}

	inline Object OpaqueProcFunc::operator ()(const Object& argument) const
	{
		return ApplyAndInvoke(argument);
	}
}

#include "detail/OpaqueProcFuncExport.hpp"

namespace Kros::Core
{
	template <typename R, typename... Args>
	inline auto OpaqueProcFunc::ExportCurriedProcedure(R (*implementation)(Args...)) -> typename detail::OpaqueProcFuncExport<R (Args...)>::curried_procedure_result_type
	{
		return detail::OpaqueProcFuncExport<R (Args...)>::ExportCurriedProcedure(implementation);
	}

	template <typename R, typename This, typename... Args>
	inline auto OpaqueProcFunc::ExportCurriedProcedure(R (This::*implementation)(Args...)) -> typename detail::OpaqueProcFuncExport<R (This, Args...)>::curried_procedure_result_type
	{
		return detail::OpaqueProcFuncExport<R (This, Args...)>::ExportCurriedProcedure(implementation);
	}

	template <typename R, typename This, typename... Args>
	inline auto OpaqueProcFunc::ExportCurriedProcedure(R (This::*implementation)(Args...) const) -> typename detail::OpaqueProcFuncExport<R (This, Args...)>::curried_procedure_result_type
	{
		return detail::OpaqueProcFuncExport<R (This, Args...)>::ExportCurriedProcedure(implementation);
	}

	template <typename F>
	inline auto OpaqueProcFunc::ExportCurriedProcedure(std::function<F> implementation) -> typename detail::OpaqueProcFuncExport<F>::curried_procedure_result_type
	{
		return detail::OpaqueProcFuncExport<F>::ExportCurriedProcedure(std::move(implementation));
	}

	template <typename F>
	inline auto OpaqueProcFunc::ExportCurriedProcedure(Utils::move_only_function<F> implementation) -> typename detail::OpaqueProcFuncExport<F>::curried_procedure_result_type
	{
		return detail::OpaqueProcFuncExport<F>::ExportCurriedProcedure(std::move(implementation));
	}
}

#endif
