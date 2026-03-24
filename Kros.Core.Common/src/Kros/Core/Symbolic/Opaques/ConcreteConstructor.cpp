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

#include "ConcreteConstructor.hpp"

#include "Kros/Core/Symbolic/detail/ObjectCasters/Opaques.hpp"

#include "OpaqueConcreteConstructor.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

bool ObjectCaster<ConcreteConstructor>::Is(const Object& obj)
{
	return obj.Is<Constructor>() and object_cast<Constructor>(obj).GetInfo().IsConcrete;
}

Object ObjectCaster<ConcreteConstructor>::ToObject(const ConcreteConstructor& obj)
{
	return Object(Constructor(obj));
}

ConcreteConstructor ObjectCaster<ConcreteConstructor>::FromObject(const Object& obj)
{
	return ConcreteConstructor(object_cast<Constructor>(obj));
}

ConcreteConstructor::operator Constructor() const
{
	return mValue;
}

OpaqueAccess ConcreteConstructor::CreateInstance() const
{
	return OpaqueConcreteConstructor(mValue.ResolveToOpaque()).CreateInstance();
}
