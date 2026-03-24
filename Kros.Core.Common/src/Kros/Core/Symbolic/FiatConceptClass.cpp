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

#include "FiatConceptClass.hpp"

#include "Standard/Standard.hpp"

using namespace std;
using namespace Kros::Core;
using namespace Kros::Core::detail;

FiatDataClass FiatConceptClass::symbolic_type()
{
	return Standard::FiatConceptClass::value();
}

FiatConceptClass::FiatConceptClass(Symbol name, ConceptClassInfo info) :
	mName(move(name)),
	mInfo(move(info))
{
}

string FiatConceptClass::to_string() const
{
	ostringstream str;

	// TODO: Include Info?
	str << "fiatconceptclass \"" << mName << "\"";
	return str.str();
}

Symbol FiatConceptClass::GetName() const
{
	return mName;
}

const ConceptClassInfo& FiatConceptClass::GetInfo() const
{
	return mInfo;
}
