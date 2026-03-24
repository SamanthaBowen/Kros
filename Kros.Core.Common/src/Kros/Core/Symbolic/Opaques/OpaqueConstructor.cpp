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

#include "OpaqueProc.hpp"

#include "Kros/Core/Symbolic/detail/Serializers/Object.hpp"
#include "Kros/Core/Symbolic/detail/Serializers/Opaques.hpp"
#include "Kros/Core/Symbolic/Standard/Standard.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;
using namespace Kros::Core::Expressions;

OpaqueConstructor::OpaqueConstructor(const Struct& other) :
	Function(object_cast<OpaqueConstructorFunc>(other.at(Standard::OpaqueConstructor::Function::symbol()))),
	Argument(other.at(Standard::OpaqueConstructor::Argument::symbol()))
{
}

OpaqueConstructor::operator Struct() const
{
	return
		{
			{ (Symbol)Standard::OpaqueConstructor::Function::symbol(), (Object)Function },
			{ (Symbol)Standard::OpaqueConstructor::Argument::symbol(), Argument },
		};
}

FiatDataClass OpaqueConstructor::symbolic_type()
{
	return Standard::OpaqueConstructor::value();
}

string OpaqueConstructor::to_string() const
{
	return Function.to_string() + "(" + Argument.to_literal_string() + ")";
}
