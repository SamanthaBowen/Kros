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

#include "DataClass.hpp"

#include <mutex>
#include <shared_mutex>
#include <unordered_map>

#include "Kros/Core/Symbolic/Object.hpp"

#include "Standard/Standard.hpp"
#include "detail/ObjectCasters/Types.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

bool ObjectCaster<DataClass>::Is(const Object& obj)
{
	if (obj.mData.Type.GetPrimitiveType() == ObjectPrimitiveType::FiatDataClass)
		return true;
	else
		return false;
}

Object ObjectCaster<DataClass>::ToObject(const DataClass& val)
{
	return visit([](auto&& arg) { return (Object)arg; }, val.mImpl);
}

DataClass ObjectCaster<DataClass>::FromObject(const Object& obj)
{
	return DataClass::MakeImplVariant(obj);
}

DataClass::ImplVariant DataClass::MakeImplVariant(const Object& obj)
{
	if (obj.mData.Type.GetPrimitiveType() == ObjectPrimitiveType::FiatDataClass)
		return object_cast<FiatDataClass>(obj);
	else
		throw bad_cast();
}

FiatConceptClass DataClass::symbolic_type()
{
	return Standard::DataClass::value();
}

DataClass::DataClass(ImplVariant value) :
	mImpl(move(value))
{
}

DataClass::DataClass(FiatDataClass other) :
	mImpl(move(other))
{
}

DataClass::operator FiatDataClass() const
{
	return get<FiatDataClass>(mImpl);
}

string DataClass::to_string() const
{
	return visit([](auto&& arg) { return arg.to_string(); }, mImpl);
}

int DataClass::arbitrary_compare(const DataClass& rhs) const
{
	return Object(*this).arbitrary_compare(rhs);
}

bool DataClass::IsFiatDataClass() const
{
	return get_if<FiatDataClass>(&mImpl);
}

bool DataClass::SubtypeOf(const ConceptClass& type) const
{
	// TODO: Cache indirect bases.
	for (const auto &directConceptBase : GetInfo().DirectConceptBases)
	{
		if (directConceptBase.SubtypeOf(type))
			return true;
	}

	return false;
}

bool DataClass::SubtypeOf(const DataClass& type) const
{
	// TODO: Implement bases.

	return *this == type;
}

const DataClassInfo& DataClass::GetInfo() const
{
	return visit([](auto&& arg) -> const DataClassInfo& { return arg.GetInfo(); }, mImpl);
}

Symbol DataClass::GetPreferredCanonicalField() const
{
	const auto& canonicalFields = GetCanonicalFields();
	const auto canonicalFieldsCount = canonicalFields.size();

	if (canonicalFieldsCount == 1)
		return *canonicalFields.begin();
	else if (canonicalFieldsCount == 0)
		throw logic_error("Not specified canonical fields.");
	else
		throw logic_error("Internal Kros Error: Multiple canonical fields not yet supported.");
}

const unordered_set<Symbol>& DataClass::GetCanonicalFields() const
{
	return GetInfo().CanonicalFields;
}
