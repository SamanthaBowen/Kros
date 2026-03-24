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

#include "FiatDataClass.hpp"

#include "detail/FiatDataClassImpl.hpp"
#include "Standard/Standard.hpp"

#include "DataClass.hpp"

using namespace std;
using namespace Kros::Core;
using namespace Kros::Core::detail;

FiatDataClass FiatDataClass::symbolic_type()
{
	return Standard::FiatDataClass::value();
}

FiatDataClass::FiatDataClass(Symbol name, DataClassInfo info) :
	mImpl(make_shared<FiatDataClassImpl>(FiatDataClassImpl { move(name), move(info) }))
{
	Validate();
}

FiatDataClass::~FiatDataClass()
{
}

bool FiatDataClass::operator ==(const FiatDataClass& rhs) const
{
	return *mImpl == *(rhs.mImpl);
}

bool FiatDataClass::operator !=(const FiatDataClass& rhs) const
{
	return *this != rhs;
}

size_t FiatDataClass::hash_code() const
{
	return mImpl->hash_code();
}

string FiatDataClass::to_string() const
{
	ostringstream str;

	str << "fiatdataclass \"" << GetName() << "\" { CanonicalFields={";

	const DataClassInfo& info = GetInfo();

	bool isFirst = true;
	
	for (const auto& canonicalField : info.CanonicalFields)
	{
		if (exchange(isFirst, false))
			str << " ";
		else
			str << ", ";

		str << canonicalField;
	}

	str << " } }";
	return str.str();
}

Symbol FiatDataClass::GetName() const
{
	return mImpl->Name;
}

const DataClassInfo& FiatDataClass::GetInfo() const
{
	return mImpl->Info;
}

bool FiatDataClass::SubtypeOf(const ConceptClass& type) const
{
	// TODO: Cache indirect bases.
	for (const auto &directConceptBase : GetInfo().DirectConceptBases)
	{
		if (directConceptBase.SubtypeOf(type))
			return true;
	}

	return false;
}

bool FiatDataClass::SubtypeOf(const DataClass& type) const
{
	// TODO: Implement bases.

	return DataClass(*this) == type;
}

void FiatDataClass::Validate()
{
	const auto& info = GetInfo();

	for (const auto &directConceptBase : info.DirectConceptBases)
	{
		if (!directConceptBase.GetIsCompliedBy(info))
			throw logic_error("Data Class does not comply with base Concept Class requirements.");
	}
}
