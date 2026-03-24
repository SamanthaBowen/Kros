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

#include "Procedure.hpp"

#include "detail/ObjectCasters/Functions.hpp"

#include "Standard/Standard.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

namespace
{
	using ProcedureVariant = std::variant<ReturnProc, OpaqueProc>;

	ProcedureVariant MakeProcedureVariant(Object obj)
	{
		if (obj.Is(Standard::ReturnProc::value()))
			return object_cast<ReturnProc>(obj);
		if (obj.Is(Standard::OpaqueProc::value()))
			return object_cast<OpaqueProc>(obj);
		else
		{
			cerr << "MakeProcedureVariant custom procedure types not yet implemented" << endl;
			// TODO: customprocedure
			throw bad_cast();
		}
	}
}

bool ObjectCaster<Procedure>::Is(const Object& obj)
{
	if (obj.Is(Standard::ReturnProc::value()))
		return true;
	if (obj.Is(Standard::OpaqueProc::value()))
		return true;
	else
		return false;
}

Object ObjectCaster<Procedure>::ToObject(const Procedure& obj)
{
	return Object(obj);
}

Procedure ObjectCaster<Procedure>::FromObject(const Object& obj)
{
	return MakeProcedureVariant(obj);
}

Procedure::Procedure(ProcedureVariant value) :
	mValue(move(value))
{
}

Object Procedure::Invoke() const
{
	return visit([](auto&& arg) { return arg.Invoke(); }, mValue);
}
