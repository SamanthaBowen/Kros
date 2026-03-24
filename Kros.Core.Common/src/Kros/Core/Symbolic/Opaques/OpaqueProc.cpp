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
#include "Kros/Core/Symbolic/detail/Serializers/Functions.hpp"
#include "Kros/Core/Symbolic/Standard/Standard.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;
using namespace Kros::Core::Expressions;

void Serializer<OpaqueProc>::Skip(array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta)
{
	Serializer<OpaqueProcFunc>::Skip(data, meta, outMeta);
	Serializer<Object>::Skip(data, meta, outMeta);
}

OpaqueProc Serializer<OpaqueProc>::Read(array_view<uint8_t>& data, const ObjectDataMeta* meta)
{
	auto function = Serializer<OpaqueProcFunc>::Read(data, meta);
	auto argument = Serializer<Object>::Read(data, meta);

	return OpaqueProc { function, argument };
}

void Serializer<OpaqueProc>::Write(vector<uint8_t>& data, ObjectDataMeta* meta, const OpaqueProc& obj)
{
	Serializer<OpaqueProcFunc>::Write(data, meta, obj.Function);
	Serializer<Object>::Write(data, meta, obj.Argument);
}

FiatDataClass OpaqueProc::symbolic_type()
{
	return Standard::OpaqueProc::value();
}

OpaqueProc::OpaqueProc(const Struct& other) :
	Function(object_cast<OpaqueProcFunc>(other.at(Standard::OpaqueProc::Function::symbol()))),
	Argument(other.at(Standard::OpaqueProc::Argument::symbol()))
{
}

OpaqueProc::operator Struct() const
{
	return
		{
			{ (Symbol)Standard::OpaqueProc::Function::symbol(), (Object)Function },
			{ (Symbol)Standard::OpaqueProc::Argument::symbol(), Argument }
		};
}

string OpaqueProc::to_string() const
{
	return Function.to_string() + "(" + Argument.to_literal_string() + ")";
}
