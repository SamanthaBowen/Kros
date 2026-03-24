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

#ifndef Kros_Core_Symbolic_Opaques_detail_OpaqueProcFuncExport_hpp
#define Kros_Core_Symbolic_Opaques_detail_OpaqueProcFuncExport_hpp

#include <functional>

#include "Kros/Core/Symbolic/Void.hpp"
#include "Kros/Core/Symbolic/Lambda.hpp"
#include "Kros/Core/Symbolic/Expressions/Apply.hpp"
#include "Kros/Core/Symbolic/Expressions/ComposeList.hpp"

namespace Kros::Core
{
	class OpaqueProc;
	class OpaqueProcFunc;
	class Function;
}

namespace Kros::Core::detail
{
	template <typename F>
	class OpaqueProcFuncExportImpl;

	class OpaqueProcFuncExportImplBase
	{
		template <typename F>
		friend class OpaqueProcFuncExportImpl;

		private:
			static Function CurryProcFunc(OpaqueProcFunc tupleUncurried, size_t argsCount);
	};

	template <typename R>
	class OpaqueProcFuncExportImpl<R ()>
	{
		public:
			using curried_procedure_result_type = OpaqueProc;

			template <typename F>
			static OpaqueProcFunc ExportVoidUncurriedProcFunc(F&& implementation);

			template <typename F>
			static curried_procedure_result_type ExportCurriedProcedure(F&& implementation);
	};

	template <typename R, typename Arg>
	class OpaqueProcFuncExportImpl<R (Arg)>
	{
		public:
			using curried_procedure_result_type = OpaqueProcFunc;

			template <typename F>
			static OpaqueProcFunc ExportProcFunc(F&& implementation);

			template <typename F>
			static curried_procedure_result_type ExportCurriedProcedure(F&& implementation);
	};

	template <typename R, typename Arg0, typename Arg1, typename... ArgsRemaining>
	class OpaqueProcFuncExportImpl<R (Arg0, Arg1, ArgsRemaining...)> :
		private OpaqueProcFuncExportImplBase
	{
		public:
			using curried_procedure_result_type = Function;

			template <typename F>
			static OpaqueProcFunc ExportTupleUncurriedProcFunc(F&& implementation);

			template <typename F>
			static curried_procedure_result_type ExportCurriedProcedure(F&& implementation);
	};

	template <typename F>
	class OpaqueProcFuncExport;

	template <typename R, typename... Args>
	class OpaqueProcFuncExport<R (Args...)> :
		public OpaqueProcFuncExportImpl<R (Args...)>
	{
	};
}

#include "Kros/Core/Symbolic/Opaques/detail/OpaqueProcFunc.hpp"

namespace Kros::Core::detail
{
	template <typename R>
	template <typename F>
	inline OpaqueProcFunc OpaqueProcFuncExportImpl<R ()>::ExportVoidUncurriedProcFunc(F&& implementation)
	{
		return
			OpaqueProcFunc
			(
				[implementation { std::forward<F>(implementation) }] (const Object& arg) -> Object
				{
					const auto voidArg = object_cast<Void>(arg);

					if constexpr (std::is_same_v<R, void>)
						return std::invoke(implementation), Void();
					else
						return (Object)(std::invoke(implementation));
				}
			);
	}

	template <typename R, typename Arg>
	template <typename F>
	inline OpaqueProcFunc OpaqueProcFuncExportImpl<R (Arg)>::ExportProcFunc(F&& implementation)
	{
		return
			OpaqueProcFunc
			(
				[implementation { std::forward<F>(implementation) }] (const Object& arg) -> Object
				{
					if constexpr (std::is_same_v<R, void>)
						return std::invoke(implementation, object_cast<Arg>(arg)), Void();
					else
						return (Object)(std::invoke(implementation, (Arg)arg));
				}
			);
	}

	template <typename R, typename Arg0, typename Arg1, typename... ArgsRemaining>
	template <typename F>
	inline OpaqueProcFunc OpaqueProcFuncExportImpl<R (Arg0, Arg1, ArgsRemaining...)>::ExportTupleUncurriedProcFunc(F&& implementation)
	{
		return
			OpaqueProcFunc
			(
				[implementation { std::forward<F>(implementation) }] (const Object& arg)
				{
					auto argAsTuple = object_cast<std::tuple<Arg0, Arg1, ArgsRemaining...>>(arg);

					if constexpr (std::is_same_v<R, void>)
						return std::apply(implementation, std::move(argAsTuple)), Void();
					else
						return std::apply(implementation, std::move(argAsTuple));
				}
			);
	}
}

#include "Kros/Core/Symbolic/Function.hpp"
#include "Kros/Core/Symbolic/Opaques/OpaqueProc.hpp"

namespace Kros::Core::detail
{
	template <typename R>
	template <typename F>
	inline typename OpaqueProcFuncExportImpl<R ()>::curried_procedure_result_type
	OpaqueProcFuncExportImpl<R ()>::ExportCurriedProcedure(F&& implementation)
	{
		return OpaqueProc { ExportVoidUncurriedProcFunc(std::forward<F>(implementation)), Void() };
	}

	template <typename R, typename Arg>
	template <typename F>
	inline typename OpaqueProcFuncExportImpl<R (Arg)>::curried_procedure_result_type
	OpaqueProcFuncExportImpl<R (Arg)>::ExportCurriedProcedure(F&& implementation)
	{
		return ExportProcFunc(std::forward<F>(implementation));
	}

	template <typename R, typename Arg0, typename Arg1, typename... ArgsRemaining>
	template <typename F>
	inline typename OpaqueProcFuncExportImpl<R (Arg0, Arg1, ArgsRemaining...)>::curried_procedure_result_type
	OpaqueProcFuncExportImpl<R (Arg0, Arg1, ArgsRemaining...)>::ExportCurriedProcedure(F&& implementation)
	{
		static const auto argsCount = 2 + sizeof...(ArgsRemaining);

		return CurryProcFunc(ExportTupleUncurriedProcFunc(std::forward<F>(implementation)), argsCount);
	}
}

#endif
