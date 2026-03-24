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

#include "ConceptClass.hpp"

#include "Object.hpp"
#include "detail/ObjectCasters/Types.hpp"
#include "Opaques/OpaqueClassInfo.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

bool ObjectCaster<ConceptClass>::Is(const Object& obj)
{
	if (obj.mData.Type.GetPrimitiveType() == ObjectPrimitiveType::FiatConceptClass)
		return true;
	else
		return false;
}

Object ObjectCaster<ConceptClass>::ToObject(const ConceptClass& val)
{
	return visit([](auto&& arg) { return (Object)arg; }, val.mValue);
}

ConceptClass ObjectCaster<ConceptClass>::FromObject(const Object& obj)
{
	return ConceptClass::MakeImplVariant(obj);
}

ConceptClass::ImplVariant ConceptClass::MakeImplVariant(const Object& obj)
{
	if (obj.mData.Type.GetPrimitiveType() == ObjectPrimitiveType::FiatConceptClass)
		return object_cast<FiatConceptClass>(obj);
	else
		throw bad_cast();
}

string ConceptClass::to_string() const
{
	return visit([](auto&& arg) { return arg.to_string(); }, mValue);
}

int ConceptClass::arbitrary_compare(const ConceptClass& rhs) const
{
	return Object(*this).arbitrary_compare(rhs);
}

bool ConceptClass::SubtypeOf(const ConceptClass& type) const
{
	if (*this == type)
		return true;
	else
	{
		const auto& directConceptBases = GetInfo().DirectConceptBases;

		for (const auto& directBase : directConceptBases)
		{
			if (directBase.SubtypeOf(type))
				return true;
		}
	}

	return false;
}

bool ConceptClass::SubtypeOf(const DataClass& type) const
{
	const auto& directRequiredDataBases = GetInfo().DirectRequiredDataBases;
	for (const auto& directBase : directRequiredDataBases)
	{
		if (directBase.SubtypeOf(type))
			return true;
	}

	const auto& directRequiredOpaqueBases = GetInfo().DirectRequiredOpaqueBases;
	for (const auto& directBase : directRequiredOpaqueBases)
	{
		if (directBase.SubtypeOf(type))
			return true;
	}

	const auto& directConceptBases = GetInfo().DirectConceptBases;
	for (const auto& directBase : directConceptBases)
	{
		if (directBase.SubtypeOf(type))
			return true;
	}

	return false;
}

bool ConceptClass::SubtypeOf(const OpaqueClass& type) const
{
	const auto& directRequiredOpaqueBases = GetInfo().DirectRequiredOpaqueBases;
	for (const auto& directBase : directRequiredOpaqueBases)
	{
		if (directBase.SubtypeOf(type))
			return true;
	}

	const auto& directConceptBases = GetInfo().DirectConceptBases;
	for (const auto& directBase : directConceptBases)
	{
		if (directBase.SubtypeOf(type))
			return true;
	}

	return false;
}

const ConceptClassInfo& ConceptClass::GetInfo() const
{
	return visit([](auto&& arg) -> const ConceptClassInfo& { return arg.GetInfo(); }, mValue);
}

bool ConceptClass::GetIsCompliedBy(const DataClassInfo& info) const
{
	const auto& directRequiredDataBases = GetInfo().DirectRequiredDataBases;
	for (const auto& directBase : directRequiredDataBases)
	{
		if (!info.StrictSubtypeOf(directBase))
			return false;
	}

	const auto& directRequiredOpaqueBases = GetInfo().DirectRequiredOpaqueBases;
	for (const auto& directBase : directRequiredOpaqueBases)
		return false;

	const auto& directConceptBases = GetInfo().DirectConceptBases;
	for (const auto& directBase : directConceptBases)
	{
		if (!directBase.GetIsCompliedBy(info))
			return false;
	}

	return true;
}

bool ConceptClass::GetIsCompliedBy(const OpaqueClassInfo& info) const
{
	const auto& directRequiredDataBases = GetInfo().DirectRequiredDataBases;
	for (const auto& directBase : directRequiredDataBases)
	{
		if (!info.SubtypeOf(directBase))
			return false;
	}

	const auto& directRequiredOpaqueBases = GetInfo().DirectRequiredOpaqueBases;
	for (const auto& directBase : directRequiredOpaqueBases)
	{
		if (!info.StrictSubtypeOf(directBase))
			return false;
	}

	const auto& directConceptBases = GetInfo().DirectConceptBases;
	for (const auto& directBase : directConceptBases)
	{
		if (!directBase.GetIsCompliedBy(info))
			return false;
	}

	return true;
}
