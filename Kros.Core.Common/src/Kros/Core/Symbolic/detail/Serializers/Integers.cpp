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

#include "Integers.hpp"

#include "Collections.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

namespace
{
	array<uint8_t, 2> ToLittleEndian(uint16_t value)
	{
		return { uint8_t(value), uint8_t(value >> 8) };
	}

	array<uint8_t, 4> ToLittleEndian(uint32_t value)
	{
		return
			{
				uint8_t(value), uint8_t(value >> 8),
				uint8_t(value >> 16), uint8_t(value >> 24)
			};
	}

	array<uint8_t, 8> ToLittleEndian(uint64_t value)
	{
		return
			{
				uint8_t(value), uint8_t(value >> 8),
				uint8_t(value >> 16), uint8_t(value >> 24),
				uint8_t(value >> 32), uint8_t(value >> 40),
				uint8_t(value >> 48), uint8_t(value >> 56)
			};
	}

	uint16_t FromLittleEndian(array<uint8_t, 2> littleEndian)
	{
		return
			uint16_t(get<0>(littleEndian)) |
			(uint16_t(get<1>(littleEndian)) << 8);
	}

	uint32_t FromLittleEndian(array<uint8_t, 4> littleEndian)
	{
		return
			uint32_t(get<0>(littleEndian)) |
			(uint32_t(get<1>(littleEndian)) << 8) |
			(uint32_t(get<2>(littleEndian)) << 16) |
			(uint32_t(get<3>(littleEndian)) << 24);
	}

	uint64_t FromLittleEndian(array<uint8_t, 8> littleEndian)
	{
		return
			uint64_t(get<0>(littleEndian)) |
			(uint64_t(get<1>(littleEndian)) << 8) |
			(uint64_t(get<2>(littleEndian)) << 16) |
			(uint64_t(get<3>(littleEndian)) << 24) |
			(uint64_t(get<4>(littleEndian)) << 32) |
			(uint64_t(get<5>(littleEndian)) << 40) |
			(uint64_t(get<6>(littleEndian)) << 48) |
			(uint64_t(get<7>(littleEndian)) << 56);
	}
}

void Serializer<uint8_t>::Skip(array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta)
{
	data = data.subspan(1);
}

void Serializer<uint16_t>::Skip(array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta)
{
	data = data.subspan(2);
}

void Serializer<uint32_t>::Skip(array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta)
{
	data = data.subspan(4);
}

void Serializer<uint64_t>::Skip(array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta)
{
	data = data.subspan(8);
}

uint8_t Serializer<uint8_t>::Read(array_view<uint8_t>& data, const ObjectDataMeta* meta)
{
	auto result = data.at(0);
	Skip(data, meta, nullptr);
	return result;
}

void Serializer<uint8_t>::Write(vector<uint8_t>& data, ObjectDataMeta* meta, uint8_t obj)
{
	data.push_back(obj);
}

uint16_t Serializer<uint16_t>::Read(array_view<uint8_t>& data, const ObjectDataMeta* meta)
{
	return FromLittleEndian(Serializer<array<uint8_t, 2>>::Read(data, meta));
}

uint32_t Serializer<uint32_t>::Read(array_view<uint8_t>& data, const ObjectDataMeta* meta)
{
	return FromLittleEndian(Serializer<array<uint8_t, 4>>::Read(data, meta));
}

uint64_t Serializer<uint64_t>::Read(array_view<uint8_t>& data, const ObjectDataMeta* meta)
{
	return FromLittleEndian(Serializer<array<uint8_t, 8>>::Read(data, meta));
}

void Serializer<uint16_t>::Write(vector<uint8_t>& data, ObjectDataMeta* meta, uint16_t obj)
{
	Serializer<array<uint8_t, 2>>::Write(data, meta, ToLittleEndian(obj));
}

void Serializer<uint32_t>::Write(vector<uint8_t>& data, ObjectDataMeta* meta, uint32_t obj)
{
	Serializer<array<uint8_t, 4>>::Write(data, meta, ToLittleEndian(obj));
}

void Serializer<uint64_t>::Write(vector<uint8_t>& data, ObjectDataMeta* meta, uint64_t obj)
{
	Serializer<array<uint8_t, 8>>::Write(data, meta, ToLittleEndian(obj));
}
