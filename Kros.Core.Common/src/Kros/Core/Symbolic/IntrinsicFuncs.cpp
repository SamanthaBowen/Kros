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

#include "IntrinsicFuncs.hpp"

#include "detail/Serializers/Functions.hpp"
#include "detail/Serializers/Reflection.hpp"
#include "Kros/Core/Symbolic/Object.hpp"
#include "Standard/Standard.hpp"

#include "Kros/Core/Symbolic/Opaques/OpaqueClassPrivate.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

void Serializer<IntrinsicFunc>::Skip(array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta)
{
	Serializer<Symbol>::Skip(data, meta, outMeta);
}

IntrinsicFunc Serializer<IntrinsicFunc>::Read(array_view<uint8_t>& data, const ObjectDataMeta* meta)
{
	return IntrinsicFunc { Serializer<Symbol>::Read(data, meta) };
}

void Serializer<IntrinsicFunc>::Write(vector<uint8_t>& data, ObjectDataMeta* meta, const IntrinsicFunc& obj)
{
	Serializer<Symbol>::Write(data, meta, obj.GetName());
}

IntrinsicFunc::IntrinsicFunc(Symbol name) :
	mName(move(name))
{
}

string IntrinsicFunc::to_string() const
{
	ostringstream str;

	str << "intrinsicfunc \"" << mName << "\"";

	return str.str();
}

Symbol IntrinsicFunc::GetName() const
{
	return mName;
}

Object IntrinsicFunc::Apply(Object arg) const
{
	static const auto privateAccess = Standard::PrivateAccess::symbol();

	if (mName == privateAccess)
	{
		if (arg == Standard::OpaqueClass::value())
			return OpaqueClassPrivate<void>::symbolic_type();
		throw logic_error("Access Levels Not Yet Fully Implemented");
	}

	throw logic_error("Invalid Intrinsic Func");
}
