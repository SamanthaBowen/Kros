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

#include "Opaques.hpp"

#include "Kros/Core/Symbolic/Opaques/OpaqueClassInfo.hpp"
#include "Kros/Core/Symbolic/Opaques/OpaqueClassInit.hpp"
#include "Kros/Core/Symbolic/Opaques/OpaqueStub.hpp"

#include "Kros/Core/Symbolic/detail/ObjectDataMeta.hpp"
#include "Kros/Core/Symbolic/Opaques/detail/OpaqueManager.hpp"

#include "Kros/Core/Symbolic/detail/Serializers/Opaques.hpp"
#include "Kros/Core/Symbolic/detail/Serializers/Collections.hpp"
#include "Kros/Core/Symbolic/detail/Serializers/Types.hpp"

#include "Integers.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

void Serializer<OpaqueStub>::Skip(array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta)
{
	auto opaqueStub = Serializer<OpaqueStub>::Read(data, meta);

	if (outMeta)
		outMeta->Add(move(opaqueStub));
}

OpaqueStub Serializer<OpaqueStub>::Read(array_view<uint8_t>& data, const ObjectDataMeta* meta)
{
	const auto id = Serializer<OpaqueId>::Read(data, meta);

	if (meta)
	{
		if (auto opaqueStub = meta->TryGetOpaqueStub(id))
			return *opaqueStub;
	}

	return OpaqueManager::UseStub(id);
}

void Serializer<OpaqueStub>::Write(vector<uint8_t>& data, ObjectDataMeta* meta, OpaqueStub obj)
{
	const auto id = obj.GetId();

	if (meta)
		meta->Add(move(obj));

	Serializer<OpaqueId>::Write(data, meta, id);
}

void Serializer<OpaqueAccess>::Skip(array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta)
{
	auto opaqueAccess = Serializer<OpaqueAccess>::Read(data, meta);

	if (outMeta)
		outMeta->Add(move(opaqueAccess));
}

OpaqueAccess Serializer<OpaqueAccess>::Read(array_view<uint8_t>& data, const ObjectDataMeta* meta)
{
	auto stub = Serializer<OpaqueStub>::Read(data, meta);

	if (meta)
	{
		if (auto opaqueAccess = meta->TryGetOpaqueAccess(stub.GetId()))
			return *opaqueAccess;
	}

	return OpaqueManager::UseAccess(move(stub));
}

void Serializer<OpaqueAccess>::Write(vector<uint8_t>& data, ObjectDataMeta* meta, OpaqueAccess obj)
{
	auto stub = obj.GetStub();

	if (meta)
		meta->Add(move(obj));

	Serializer<OpaqueStub>::Write(data, meta, move(stub));
}

void Serializer<shared_ptr<Opaque>>::Skip(array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta)
{
	Serializer<OpaqueAccess>::Skip(data, meta, outMeta);
}

shared_ptr<Opaque> Serializer<shared_ptr<Opaque>>::Read(array_view<uint8_t>& data, const ObjectDataMeta* meta)
{
	return OpaqueManager::GetOpaque(Serializer<OpaqueAccess>::Read(data, meta));
}

void Serializer<shared_ptr<Opaque>>::Write(vector<uint8_t>& data, ObjectDataMeta* meta, shared_ptr<Opaque> obj)
{
	Serializer<OpaqueAccess>::Write(data, meta, OpaqueAccess(obj));
}

void Serializer<Opaque*>::Skip(array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta)
{
	Serializer<OpaqueAccess>::Skip(data, meta, outMeta);
}

Opaque* Serializer<Opaque*>::Read(array_view<uint8_t>& data, const ObjectDataMeta* meta)
{
	return Serializer<shared_ptr<Opaque>>::Read(data, meta).get();
}

void Serializer<Opaque*>::Write(vector<uint8_t>& data, ObjectDataMeta* meta, Opaque* obj)
{
	Serializer<OpaqueAccess>::Write(data, meta, OpaqueAccess(obj));
}

void Serializer<OpaqueClassInfo>::Skip(array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta)
{
	Serializer<set<OpaqueClass>>::Skip(data, meta, outMeta);
	Serializer<set<ConceptClass>>::Skip(data, meta, outMeta);
}

OpaqueClassInfo Serializer<OpaqueClassInfo>::Read(array_view<uint8_t>& data, const ObjectDataMeta* meta)
{
	auto directOpaqueBases = Serializer<set<OpaqueClass>>::Read(data, meta);
	auto directConceptBases = Serializer<set<ConceptClass>>::Read(data, meta);

	return OpaqueClassInfo(move(directOpaqueBases), move(directConceptBases));
}

void Serializer<OpaqueClassInfo>::Write(vector<uint8_t>& data, ObjectDataMeta* meta, const OpaqueClassInfo& obj)
{
	Serializer<set<OpaqueClass>>::Write(data, meta, obj.DirectOpaqueBases);
	Serializer<set<ConceptClass>>::Write(data, meta, obj.DirectConceptBases);
}

void Serializer<OpaqueProcFunc>::Skip(array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta)
{
	Serializer<shared_ptr<Opaque>>::Skip(data, meta, outMeta);
}

OpaqueProcFunc Serializer<OpaqueProcFunc>::Read(array_view<uint8_t>& data, const ObjectDataMeta* meta)
{
	return OpaqueProcFunc(Serializer<shared_ptr<Opaque>>::Read(data, meta));
}

void Serializer<OpaqueProcFunc>::Write(vector<uint8_t>& data, ObjectDataMeta* meta, const OpaqueProcFunc& obj)
{
	Serializer<shared_ptr<Opaque>>::Write(data, meta, obj);
}
