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
					return implementation(object_cast<Arg>(arg)), Void();
				else
					return (Object)(implementation(object_cast<Arg>(arg)));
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
					return implementation(object_cast<Arg>(arg)), Void();
				else
					return (Object)(implementation(object_cast<Arg>(arg)));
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
					return std::invoke(implementation, object_cast<This&>(arg)), Void();
				else
					return std::invoke(implementation, object_cast<This&>(arg));
			}
		)
	{
	}

	namespace detail
	{
		template <typename T, typename Enable = void>
		struct is_object_castable :
			public std::false_type
		{
		};

		template <typename T>
		struct is_object_castable
		<
			T,
			std::void_t<decltype(object_cast<T>(std::declval<Object>()))>
		> :
			public std::true_type
		{
		};

		template <typename T, typename Enabled = void>
		struct TempObjectCaster;

		template <typename T>
		struct TempObjectCaster<T, std::enable_if_t<is_object_castable<T>::value>>
		{
			constexpr TempObjectCaster() = default;

			inline constexpr T operator()(const Object& obj) const
			{
				return object_cast<T>(obj);
			}
		};

		template <typename T>
		struct TempObjectCaster<T, std::enable_if_t<is_object_castable<const T&>::value and !is_object_castable<T>::value>>
		{
			constexpr TempObjectCaster() = default;

			inline constexpr const T& operator()(const Object& obj) const
			{
				return object_cast<const T&>(obj);
			}
		};

		template <typename T>
		inline auto temp_object_cast(const Object& obj) -> decltype(TempObjectCaster<T>()(std::declval<Object>()))
		{
			return TempObjectCaster<T>()(obj);
		}
	}

	template <typename R, typename This>
	OpaqueProcFunc::OpaqueProcFunc(R (This::*implementation)() const) :
		OpaqueProcFunc
		(
			[implementation] (const Object& arg) -> Object
			{
				if constexpr (std::is_same_v<R, void>)
					return std::invoke(implementation, detail::temp_object_cast<This>(arg)), Void();
				else
					return std::invoke(implementation, detail::temp_object_cast<This>(arg));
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

	// TODO: Support move only functions.
	/*
	template <typename F>
	inline auto OpaqueProcFunc::ExportCurriedProcedure(Utils::move_only_function<F> implementation) -> typename detail::OpaqueProcFuncExport<F>::curried_procedure_result_type
	{
		return detail::OpaqueProcFuncExport<F>::ExportCurriedProcedure(std::move(implementation));
	}
	*/
}

#endif
