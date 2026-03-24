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

#include "OpaqueConstructorFuncData.hpp"

#include <ios>

#include "Kros/Core/Symbolic/Struct.hpp"
#include "Kros/Core/Symbolic/Standard/Standard.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

OpaqueConstructorFuncData::OpaqueConstructorFuncData(const Struct& other) :
	Info(object_cast<ConstructorInfo>(other.at(Standard::Constructor::Info::symbol()))),
	Implementation(object_cast<Function>(other.at(Standard::OpaqueConstructorFuncData::Implementation::symbol())))
{
}

OpaqueConstructorFuncData::operator Struct() const
{
	return
		{
			{ (Symbol)Standard::Constructor::Info::symbol(), (Object)Info },
			{ (Symbol)Standard::OpaqueConstructorFuncData::Implementation::symbol(), (Object)Implementation },
		};
}

string OpaqueConstructorFuncData::to_string() const
{
	ostringstream str;

	str << boolalpha;
	str << "opaqueconstructorfuncdata { ";
	str << "Info = " << Info << ", Implementation = " << Implementation;
	str << " }";

	return str.str();
}
