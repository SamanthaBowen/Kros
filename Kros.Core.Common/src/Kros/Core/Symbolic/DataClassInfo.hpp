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

#ifndef Kros_Core_Symbolic_DataClassInfo_hpp
#define Kros_Core_Symbolic_DataClassInfo_hpp

#include <set>
#include <unordered_map>
#include <unordered_set>

#include "Symbol.hpp"

namespace Kros::Core
{
	class ConceptClass;
	class DataClass;
	class Function;
	class Object;

	struct DataClassInfo
	{
		std::unordered_map<Symbol, Object> MemberOverrides;
		std::set<ConceptClass> DirectConceptBases;
		std::unordered_set<Symbol> CanonicalFields;
		// TODO: std::map<Symbol, Function> NonBaseFieldOverrides;

		bool operator ==(const DataClassInfo& rhs) const;
		bool operator !=(const DataClassInfo& rhs) const;

		size_t hash_code() const;

		inline bool StrictSubtypeOf(const DataClass& type) const { return false; }
	};
}

namespace std
{
	template <>
	struct hash<Kros::Core::DataClassInfo>
	{
		inline size_t operator ()(const Kros::Core::DataClassInfo& obj) const
		{
			return obj.hash_code();
		}
	};
}

#include "ConceptClass.hpp"
#include "Function.hpp"
#include "Object.hpp"

#endif
