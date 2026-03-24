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

#include <Kros/Core/Symbolic/Opaques/OpaqueConcreteConstructor.hpp>

#include "detail/OpaqueManager.hpp"

using namespace std;
using namespace Kros::Core;
using namespace Kros::Core::detail;

bool ObjectCaster<OpaqueConcreteConstructor>::Is(const Object& obj)
{
	return obj.Is<OpaqueConstructor>() and object_cast<OpaqueConstructor>(obj).GetInfo().IsConcrete;
}

Object ObjectCaster<OpaqueConcreteConstructor>::ToObject(const OpaqueConcreteConstructor& obj)
{
	return OpaqueConstructor(obj);
}

OpaqueConcreteConstructor ObjectCaster<OpaqueConcreteConstructor>::FromObject(const Object& obj)
{
	return OpaqueConcreteConstructor(object_cast<OpaqueConstructor>(obj));
}

OpaqueAccess OpaqueConcreteConstructor::CreateInstance() const
{
	return OpaqueManager::Create(*this);
}

string OpaqueConcreteConstructor::to_string() const
{
	return mFunction.to_string() + "(" + Argument.to_literal_string() + ")";
}
