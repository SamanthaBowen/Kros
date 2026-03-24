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

#ifndef Kros_Core_Symbolic_Opaques_OpaqueClassInfo_hpp
#define Kros_Core_Symbolic_Opaques_OpaqueClassInfo_hpp

#include <map>
#include <set>
#include <string>
#include <variant>

namespace Kros::Core
{
	class FiatDataClass;
	class ConceptClass;
	class DataClass;
	class Object;
	class OpaqueClass;
	class Struct;
	class Symbol;

	struct OpaqueClassInfo
	{
		template <typename S>
		friend auto& operator <<(S& lhs, const OpaqueClassInfo& rhs)
		{
			return lhs << rhs.to_string();
		}

		using direct_bases = std::tuple<>;
		static FiatDataClass symbolic_type();

		std::map<Symbol, Object> MemberOverrides;
		std::set<OpaqueClass> DirectOpaqueBases;
		std::set<ConceptClass> DirectConceptBases;

		OpaqueClassInfo() = default;
		explicit OpaqueClassInfo(std::map<Symbol, Object> memberOverrides, std::set<OpaqueClass> directOpaqueBases, std::set<ConceptClass> directConceptBases);
		explicit OpaqueClassInfo(std::set<OpaqueClass> directOpaqueBases, std::set<ConceptClass> directConceptBases);
		explicit OpaqueClassInfo(std::set<std::variant<OpaqueClass, ConceptClass>> directBases);
		explicit OpaqueClassInfo(const Struct& other);

		std::set<std::variant<OpaqueClass, ConceptClass>> GetBases() const;

		explicit operator Struct() const;

		std::string to_string() const;

		bool SubtypeOf(const DataClass& type) const;
		bool StrictSubtypeOf(const OpaqueClass& type) const;
	};
};

#include "Kros/Core/Symbolic/FiatDataClass.hpp"
#include "Kros/Core/Symbolic/ConceptClass.hpp"
#include "Kros/Core/Symbolic/Symbol.hpp"
#include "Kros/Core/Symbolic/Object.hpp"
#include <Kros/Core/Symbolic/Opaques/detail/OpaqueClass.hpp>

#endif
