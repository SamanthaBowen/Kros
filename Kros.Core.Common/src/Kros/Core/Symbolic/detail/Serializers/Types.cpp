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

#include "Types.hpp"

#include "Collections.hpp"
#include "Object.hpp"
#include "Reflection.hpp"

#include "Kros/Core/Symbolic/FiatConceptClass.hpp"
#include "Kros/Core/Symbolic/FiatDataClass.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

void Serializer<ConceptClassInfo>::Skip(array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta)
{
	Serializer<set<ConceptClass>>::Skip(data, meta, outMeta);
	Serializer<set<DataClass>>::Skip(data, meta, outMeta);
	Serializer<set<OpaqueClass>>::Skip(data, meta, outMeta);
}

ConceptClassInfo Serializer<ConceptClassInfo>::Read(array_view<uint8_t>& data, const ObjectDataMeta* meta)
{
	auto directConceptBases = Serializer<set<ConceptClass>>::Read(data, meta);
	auto directRequiredDataBases = Serializer<set<DataClass>>::Read(data, meta);
	auto directRequiredOpaqueBases = Serializer<set<OpaqueClass>>::Read(data, meta);

	return ConceptClassInfo { move(directConceptBases), move(directRequiredDataBases), move(directRequiredOpaqueBases) };
}

void Serializer<ConceptClassInfo>::Write(vector<uint8_t>& data, ObjectDataMeta* meta, const ConceptClassInfo& obj)
{
	Serializer<set<ConceptClass>>::Write(data, meta, obj.DirectConceptBases);
	Serializer<set<DataClass>>::Write(data, meta, obj.DirectRequiredDataBases);
	Serializer<set<OpaqueClass>>::Write(data, meta, obj.DirectRequiredOpaqueBases);
}

void Serializer<DataClassInfo>::Skip(array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta)
{
	Serializer<unordered_map<Symbol, Object>>::Skip(data, meta, outMeta);
	Serializer<set<ConceptClass>>::Skip(data, meta, outMeta);
	Serializer<unordered_set<Symbol>>::Skip(data, meta, outMeta);
}

DataClassInfo Serializer<DataClassInfo>::Read(array_view<uint8_t>& data, const ObjectDataMeta* meta)
{
	auto memberOverrides = Serializer<unordered_map<Symbol, Object>>::Read(data, meta);
	auto directConceptBases = Serializer<set<ConceptClass>>::Read(data, meta);
	auto canonicalFields = Serializer<unordered_set<Symbol>>::Read(data, meta);

	return DataClassInfo { move(memberOverrides), move(directConceptBases), move(canonicalFields) };
}

void Serializer<DataClassInfo>::Write(vector<uint8_t>& data, ObjectDataMeta* meta, const DataClassInfo& obj)
{
	Serializer<unordered_map<Symbol, Object>>::Write(data, meta, obj.MemberOverrides);
	Serializer<set<ConceptClass>>::Write(data, meta, obj.DirectConceptBases);
	Serializer<unordered_set<Symbol>>::Write(data, meta, obj.CanonicalFields);
}

void Serializer<FiatConceptClass>::Skip(array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta)
{
	Serializer<Symbol>::Skip(data, meta, outMeta);
	Serializer<ConceptClassInfo>::Skip(data, meta, outMeta);
}

FiatConceptClass Serializer<FiatConceptClass>::Read(array_view<uint8_t>& data, const ObjectDataMeta* meta)
{
	auto name = Serializer<Symbol>::Read(data, meta);
	auto info = Serializer<ConceptClassInfo>::Read(data, meta);

	return FiatConceptClass { move(name), move(info) };
}

void Serializer<FiatConceptClass>::Write(vector<uint8_t>& data, ObjectDataMeta* meta, const FiatConceptClass& obj)
{
	Serializer<Symbol>::Write(data, meta, obj.GetName());
	Serializer<ConceptClassInfo>::Write(data, meta, obj.GetInfo());
}

void Serializer<FiatDataClass>::Skip(array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta)
{
	Serializer<Symbol>::Skip(data, meta, outMeta);
	Serializer<DataClassInfo>::Skip(data, meta, outMeta);
}

FiatDataClass Serializer<FiatDataClass>::Read(array_view<uint8_t>& data, const ObjectDataMeta* meta)
{
	auto name = Serializer<Symbol>::Read(data, meta);
	auto info = Serializer<DataClassInfo>::Read(data, meta);

	return FiatDataClass { move(name), move(info) };
}

void Serializer<FiatDataClass>::Write(vector<uint8_t>& data, ObjectDataMeta* meta, const FiatDataClass& obj)
{
	Serializer<Symbol>::Write(data, meta, obj.GetName());
	Serializer<DataClassInfo>::Write(data, meta, obj.GetInfo());
}
