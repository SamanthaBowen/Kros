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

#ifndef Kros_Core_Symbolic_Opaques_detail_OpaqueConstructorFuncExport_hpp
#define Kros_Core_Symbolic_Opaques_detail_OpaqueConstructorFuncExport_hpp

#include <set>
#include <tuple>
#include <type_traits>
#include <utility>

#include <Kros/Core/Symbolic/Opaques/OpaqueClassInfo.hpp>
#include <Kros/Core/Symbolic/Opaques/OpaqueClassInit.hpp>
#include <Kros/Core/Symbolic/Opaques/OpaqueClassCreation.hpp>
#include <Kros/Core/Symbolic/Opaques/OpaqueConstructorFunc.hpp>
#include <Kros/Core/Symbolic/Opaques/OpaqueConstructorFuncData.hpp>
#include <Kros/Core/Symbolic/Opaques/OpaqueProcFunc.hpp>
#include <Kros/Core/Symbolic/Opaques/detail/OpaqueClassPrivateBase.hpp>

#include "SymbolicConstruct.hpp"
#include "SymbolicOpaqueType.hpp"

namespace Kros::Core::detail
{
	template <typename T>
	class OpaqueConstructorFuncExport;

	class OpaqueConstructorFuncExportImpl
	{
		template <typename T>
		friend class detail::OpaqueConstructorFuncExport;

		private:
			static Function GenerateTrivialConstructorFunctionImplementation();

			static OpaqueConstructorFunc GenerateConstructorFunction
			(
				OpaqueClassPrivate<void> classPrivate,
				ConstructorInfo constructorInfo,
				Function implementation
			);
	};

	template <typename T>
	class OpaqueConstructorFuncExport
	{
		private:
			template <typename... Bases>
			struct tag {};

			inline static std::set<OpaqueClass> GetDirectBases()
			{
				return GetDirectBases(tag<symbolic_direct_bases_v<T>> {});
			}

			template <typename... Bases>
			inline static std::set<OpaqueClass> GetDirectBases(tag<std::tuple<Bases...>>)
			{
				return { Bases::symbolic_type()... };
			}

			// opaquestubof(_opaqueclass)->nothing->void!
			template <typename... Bases>
			inline static Function GenerateNontrivialConstructorFunctionImplementation(const OpaqueClassPrivate<void>& classPrivate, tag<std::tuple<Bases...>>)
			{
				return
					OpaqueProcFunc::ExportCurriedProcedure<void (OpaqueStub, const Object&)>
					(
						[&classPrivate](OpaqueStub stub, const Object& arg) -> void
						{
							(classPrivate.ConstructBase(stub, T::template get_base_constructor<Bases>(arg)), ...);
						}
					);
			}

			// opaquestubof(_opaqueclass)->nothing->void!
			inline static Function GenerateConstructorFunctionImplementation(const OpaqueClassPrivate<void>& classPrivate)
			{
				const auto& directBases = GetDirectBases();

				if (directBases.size() <= 0)
					return OpaqueConstructorFuncExportImpl::GenerateTrivialConstructorFunctionImplementation();
				else
					return GenerateNontrivialStandardConstructorFunctionImplementation(classPrivate, tag<symbolic_direct_bases_v<T>> {});
			}
		public:
			// nullable(nothing->constructor(_opaqueclass))
			inline static OpaqueConstructorFunc GenerateConstructorFunction(const OpaqueClassPrivate<T>& classPrivate)
			{
				return
					OpaqueConstructorFuncExportImpl::GenerateConstructorFunction
					(
						classPrivate,
						ConstructorInfo { !std::is_final_v<T>, !std::is_abstract_v<T> },
						GenerateConstructorFunctionImplementation(classPrivate)
					);
			}
	};
}

#include <Kros/Core/Symbolic/Opaques/OpaqueConstructorFunc.hpp>

#endif
