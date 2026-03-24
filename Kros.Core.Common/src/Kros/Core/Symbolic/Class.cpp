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

#include "Class.hpp"

#include "Object.hpp"
#include "detail/ObjectCasters/Types.hpp"
#include "detail/ObjectCasters/Opaques.hpp"

using namespace std;
using namespace Kros::Core;
using namespace Kros::Core::detail;

bool ObjectCaster<Class>::Is(const Object& obj)
{
	return ObjectCaster<Class::ValueVariant>::Is(obj);
}

Object ObjectCaster<Class>::ToObject(const Class& val)
{
	return visit([](auto&& arg) { return (Object)arg; }, val.mValue);
}

Class ObjectCaster<Class>::FromObject(const Object& obj)
{
	return Class::MakeValueVariant(obj);
}

Class::ValueVariant Class::MakeValueVariant(const Object& obj)
{
	if (obj.Is<ConceptClass>())
		return object_cast<ConceptClass>(obj);
	else if (obj.Is<DataClass>())
		return object_cast<DataClass>(obj);
	else if (obj.Is<OpaqueClass>())
		return object_cast<OpaqueClass>(obj);
	else
		throw bad_cast();
}
