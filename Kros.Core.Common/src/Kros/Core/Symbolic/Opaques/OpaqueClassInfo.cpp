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

#include "OpaqueClassInfo.hpp"

#include <Kros/Core/Symbolic/Standard/Standard.hpp>

#include "Kros/Core/Symbolic/Struct.hpp"
#include "Kros/Core/Symbolic/Standard/Standard.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

FiatDataClass OpaqueClassInfo::symbolic_type()
{
	return Standard::OpaqueClassInfo::value();
}

OpaqueClassInfo::OpaqueClassInfo(map<Symbol, Object> memberOverrides, set<OpaqueClass> directOpaqueBases, set<ConceptClass> directConceptBases) :
	MemberOverrides(move(memberOverrides)),
	DirectOpaqueBases(move(directOpaqueBases)),
	DirectConceptBases(move(directConceptBases))
{
}

OpaqueClassInfo::OpaqueClassInfo(set<OpaqueClass> directOpaqueBases, set<ConceptClass> directConceptBases) :
	DirectOpaqueBases(move(directOpaqueBases)),
	DirectConceptBases(move(directConceptBases))
{
}

OpaqueClassInfo::OpaqueClassInfo(set<variant<OpaqueClass, ConceptClass>> directBases)
{
	for (auto& directBase : directBases)
	{
		if (auto directOpaqueBase = get_if<OpaqueClass>(&directBase))
			DirectOpaqueBases.insert(move(*directOpaqueBase));
		else if (auto directConceptBase = get_if<ConceptClass>(&directBase))
			DirectConceptBases.insert(move(*directConceptBase));
	}
}

OpaqueClassInfo::OpaqueClassInfo(const Struct& other) :
	MemberOverrides(object_cast<map<Symbol, Object>>(other.at(Standard::ClassInfo::MemberOverrides::symbol()))),
	DirectOpaqueBases(object_cast<set<OpaqueClass>>(other.at(Standard::OpaqueClassInfo::DirectOpaqueBases::symbol()))),
	DirectConceptBases(object_cast<set<ConceptClass>>(other.at(Standard::OpaqueClassInfo::DirectConceptBases::symbol())))
{
}

OpaqueClassInfo::operator Struct() const
{
	return
		{
			{ (Symbol)Standard::ClassInfo::MemberOverrides::symbol(), (Object)MemberOverrides },
			{ (Symbol)Standard::OpaqueClassInfo::DirectOpaqueBases::symbol(), (Object)DirectOpaqueBases },
			{ (Symbol)Standard::OpaqueClassInfo::DirectConceptBases::symbol(), (Object)DirectConceptBases }
		};
}

string OpaqueClassInfo::to_string() const
{
	ostringstream str;

	str << "opaqueclassinfo { ";
	str << "MemberOverrides = " << ((Object)MemberOverrides).to_literal_string() << ", ";
	str << "DirectBases = { ";

	bool first = true;

	for (const auto& directBase : DirectOpaqueBases)
	{
		if (first)
			first = false;
		else
			str << ", ";

		str << ((Object)directBase).to_literal_string() << " ";
	}

	for (const auto& directBase : DirectConceptBases)
	{
		if (first)
			first = false;
		else
			str << ", ";

		str << ((Object)directBase).to_literal_string() << " ";
	}

	str << "} }";
	return str.str();
}

set<variant<OpaqueClass, ConceptClass>> OpaqueClassInfo::GetBases() const
{
	set<variant<OpaqueClass, ConceptClass>> bases;

	bases.insert(DirectOpaqueBases.begin(), DirectOpaqueBases.end());
	bases.insert(DirectConceptBases.begin(), DirectConceptBases.end());

	return bases;
}

bool OpaqueClassInfo::SubtypeOf(const DataClass& type) const
{
	return Standard::Opaque::value().SubtypeOf(type);
}

bool OpaqueClassInfo::StrictSubtypeOf(const OpaqueClass& type) const
{
	for (const auto& directBase : DirectOpaqueBases)
	{
		if (directBase.SubtypeOf(type))
			return true;
	}

	return false;
}
