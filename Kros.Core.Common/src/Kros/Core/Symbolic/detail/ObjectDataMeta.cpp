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

#include <Kros/Core/Symbolic/detail/ObjectDataMeta.hpp>

#include <Kros/Core/Symbolic/Opaques/OpaqueAccess.hpp>
#include <Kros/Core/Symbolic/Opaques/OpaqueStub.hpp>

using namespace std;
using namespace Kros::Core;
using namespace Kros::Core::detail;

ObjectDataMeta::ObjectDataMeta()
{
}

ObjectDataMeta::ObjectDataMeta(const ObjectDataMeta& other) :
	mOpaqueAccesses(other.mOpaqueAccesses),
	mOpaqueStubs(other.mOpaqueStubs)
{
}

ObjectDataMeta::ObjectDataMeta(ObjectDataMeta&& other) :
	mOpaqueAccesses(move(other.mOpaqueAccesses)),
	mOpaqueStubs(move(other.mOpaqueStubs))
{
}

ObjectDataMeta::~ObjectDataMeta()
{
}

ObjectDataMeta& ObjectDataMeta::operator =(const ObjectDataMeta& other)
{
	mOpaqueAccesses = other.mOpaqueAccesses;
	mOpaqueStubs = other.mOpaqueStubs;
	return *this;
}

ObjectDataMeta& ObjectDataMeta::operator =(ObjectDataMeta&& other)
{
	mOpaqueAccesses = move(other.mOpaqueAccesses);
	mOpaqueStubs = move(other.mOpaqueStubs);
	return *this;
}

optional<OpaqueAccess> ObjectDataMeta::TryGetOpaqueAccess(OpaqueId id) const
{
	for (const auto& access : mOpaqueAccesses)
	{
		if (access.GetId() == id)
			return access;
	}

	return nullopt;
}

optional<OpaqueStub> ObjectDataMeta::TryGetOpaqueStub(OpaqueId id) const
{
	for (const auto& stub : mOpaqueStubs)
	{
		if (stub.GetId() == id)
			return stub;
	}

	return nullopt;
}

void ObjectDataMeta::Add(OpaqueAccess access)
{
	mOpaqueAccesses.push_back(move(access));
}

void ObjectDataMeta::Add(OpaqueStub stub)
{
	mOpaqueStubs.push_back(move(stub));
}

void ObjectDataMeta::Add(const ObjectDataMeta& meta)
{
	mOpaqueAccesses.insert(mOpaqueAccesses.end(), meta.mOpaqueAccesses.begin(), meta.mOpaqueAccesses.end());
	mOpaqueStubs.insert(mOpaqueStubs.end(), meta.mOpaqueStubs.begin(), meta.mOpaqueStubs.end());
}

vector<OpaqueAccess> ObjectDataMeta::MoveOpaqueAccesses()
{
	return move(mOpaqueAccesses);
}

vector<OpaqueStub> ObjectDataMeta::MoveOpaqueStubs()
{
	return move(mOpaqueStubs);
}
