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

#include "Basic.hpp"

#include "Integers.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

void Serializer<bool>::Skip(array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta)
{
	return Serializer<uint8_t>::Skip(data, meta, outMeta);
}

bool Serializer<bool>::Read(array_view<uint8_t>& data, const ObjectDataMeta* meta)
{
	return Serializer<uint8_t>::Read(data, meta) > 0;
}

void Serializer<bool>::Write(vector<uint8_t>& data, ObjectDataMeta* meta, bool obj)
{
	Serializer<uint8_t>::Write(data, meta, obj ? 1 : 0);
}
