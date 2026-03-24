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

#include <Kros/Core/Symbolic/Opaques/OpaqueClass.hpp>

#include <mutex>
#include <shared_mutex>
#include <unordered_map>

#include <Kros/Utils/Casts.hpp>

#include "Kros/Core/Symbolic/Opaques/detail/OpaqueClassImpl.hpp"

#include "Kros/Core/Symbolic/detail/Serializers/Types.hpp"
#include "Kros/Core/Symbolic/detail/Serializers/Opaques.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

void Serializer<OpaqueClass>::Skip(array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta)
{
	Serializer<shared_ptr<OpaqueClassImpl>>::Skip(data, meta, outMeta);
}

OpaqueClass Serializer<OpaqueClass>::Read(array_view<uint8_t>& data, const ObjectDataMeta* meta)
{
	return OpaqueClass(Serializer<shared_ptr<OpaqueClassImpl>>::Read(data, meta));
}

void Serializer<OpaqueClass>::Write(vector<uint8_t>& data, ObjectDataMeta* meta, OpaqueClass obj)
{
	Serializer<shared_ptr<OpaqueClassImpl>>::Write(data, meta, obj.mImpl);
}

OpaqueClass::operator Object() const
{
	return (std::shared_ptr<Opaque>)(*this);
}
