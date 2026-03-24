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

#include "ConstructorInfo.hpp"

#include <ios>

#include "Kros/Core/Symbolic/Struct.hpp"
#include "Kros/Core/Symbolic/Standard/Opaques.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

FiatDataClass ConstructorInfo::symbolic_type()
{
	return Standard::OpaqueClassInit::value();
}

ConstructorInfo::ConstructorInfo(const Struct& other) :
	IsBase(object_cast<bool>(other.at(Standard::ConstructorInfo::IsBase::symbol()))),
	IsConcrete(object_cast<bool>(other.at(Standard::ConstructorInfo::IsConcrete::symbol())))
{
}

ConstructorInfo::operator Struct() const
{
	return
		{
			{ (Symbol)Standard::ConstructorInfo::IsBase::symbol(), (Object)IsBase },
			{ (Symbol)Standard::ConstructorInfo::IsConcrete::symbol(), (Object)IsConcrete },
		};
}

string ConstructorInfo::to_string() const
{
	ostringstream str;

	str << boolalpha;
	str << "constructorinfo { ";
	str << "IsBase = " << IsBase << ", IsConcrete = " << IsConcrete;
	str << " }";

	return str.str();
}
