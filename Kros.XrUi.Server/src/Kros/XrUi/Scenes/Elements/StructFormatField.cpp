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

#include "StructFormatField.hpp"

#include <Kros/Utils/Hash/hash.hpp>

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Utils::Math;
using namespace Kros::XrUi::Scenes;

StructFormatField::StructFormatField(size_t offsetInBits, struct Attribute attribute, ElementFormat format) :
	Attribute(std::move(attribute)),
	OffsetInBits(offsetInBits),
	Format(std::move(format))
{
}

size_t StructFormatField::hash_code() const
{
	return combined_hash(Attribute, OffsetInBits, Format);
}

optional<size_t> StructFormatField::TryGetOffsetInBytes() const
{
	return try_divide_evenly(OffsetInBits, 8);
}
