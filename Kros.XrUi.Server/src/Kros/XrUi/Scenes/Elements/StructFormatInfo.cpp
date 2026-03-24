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

#include "StructFormatInfo.hpp"

#include <Kros/Utils/size_of.hpp>
#include <Kros/Utils/Hash/hash.hpp>
#include <Kros/Utils/Math/Functions.hpp>

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Utils::Math;
using namespace Kros::Aux::Media::Video;
using namespace Kros::XrUi::Scenes;

StructFormatInfo::StructFormatInfo(size_t size, Utils::array_view<StructFormatField> fields) :
	StructFormatInfo(impl_tag_t {}, size, std::vector<StructFormatField>(fields.begin(), fields.end()))
{
}

StructFormatInfo::StructFormatInfo(Utils::array_view<StructFormatField> fields) :
	StructFormatInfo(impl_tag_t {}, std::vector<StructFormatField>(fields.begin(), fields.end()))
{
}

StructFormatInfo::StructFormatInfo(impl_tag_t, size_t size, vector<StructFormatField> fields) :
	mSize(size),
	mFields(move(fields))
{
	size_t endInBits = 0;

	for (const auto &field : mFields)
		endInBits = max(endInBits, field.OffsetInBits + field.Format.GetSizeInBits());
	
	if ((8 * mSize / sizeof(uint8_t)) < endInBits)
		throw invalid_argument("Fields do not all fit in element.");
}

StructFormatInfo::StructFormatInfo(impl_tag_t, vector<StructFormatField> fields) :
	mFields(move(fields))
{
	size_t endInBits = 0;

	for (const auto &field : mFields)
		endInBits = max(endInBits, field.OffsetInBits + field.Format.GetSizeInBits());

	mSize = divide_round_away_from_zero(endInBits * sizeof(uint8_t), 8);
}

size_t StructFormatInfo::hash_code() const
{
	return combined_hash(mSize, mFields);
}

namespace
{
	StructFormatInfo ToStructFormat(PixelImageEncoding encoding)
	{
		switch (encoding)
		{
			case PixelImageEncoding::B8G8R8:
				return
					StructFormatInfo
					{
						3*sizeof(uint8_t),
						{
							{ 0*size_of_in_bits<uint8_t>, Attribute::Blue, ScalarFormat::NormalizedUInt8 },
							{ 1*size_of_in_bits<uint8_t>, Attribute::Green, ScalarFormat::NormalizedUInt8 },
							{ 2*size_of_in_bits<uint8_t>, Attribute::Red, ScalarFormat::NormalizedUInt8 },
						}
					};
			case PixelImageEncoding::R8G8B8:
				return
					StructFormatInfo
					{
						3*sizeof(uint8_t),
						{
							{ 0*size_of_in_bits<uint8_t>, Attribute::Red, ScalarFormat::NormalizedUInt8 },
							{ 1*size_of_in_bits<uint8_t>, Attribute::Green, ScalarFormat::NormalizedUInt8 },
							{ 2*size_of_in_bits<uint8_t>, Attribute::Blue, ScalarFormat::NormalizedUInt8 },
						}
					};
			case PixelImageEncoding::B8G8R8A8:
				return
					StructFormatInfo
					{
						4*sizeof(uint8_t),
						{
							{ 0*size_of_in_bits<uint8_t>, Attribute::Blue, ScalarFormat::NormalizedUInt8 },
							{ 1*size_of_in_bits<uint8_t>, Attribute::Green, ScalarFormat::NormalizedUInt8 },
							{ 2*size_of_in_bits<uint8_t>, Attribute::Red, ScalarFormat::NormalizedUInt8 },
							{ 3*size_of_in_bits<uint8_t>, Attribute::Alpha, ScalarFormat::NormalizedUInt8 },
						}
					};
			case PixelImageEncoding::R8G8B8A8:
				return
					StructFormatInfo
					{
						4*sizeof(uint8_t),
						{
							{ 0*size_of_in_bits<uint8_t>, Attribute::Red, ScalarFormat::NormalizedUInt8 },
							{ 1*size_of_in_bits<uint8_t>, Attribute::Green, ScalarFormat::NormalizedUInt8 },
							{ 2*size_of_in_bits<uint8_t>, Attribute::Blue, ScalarFormat::NormalizedUInt8 },
							{ 3*size_of_in_bits<uint8_t>, Attribute::Alpha, ScalarFormat::NormalizedUInt8 },
						}
					};
			case PixelImageEncoding::A8R8G8B8:
				return
					StructFormatInfo
					{
						4*sizeof(uint8_t),
						{
							{ 0*size_of_in_bits<uint8_t>, Attribute::Alpha, ScalarFormat::NormalizedUInt8 },
							{ 1*size_of_in_bits<uint8_t>, Attribute::Red, ScalarFormat::NormalizedUInt8 },
							{ 2*size_of_in_bits<uint8_t>, Attribute::Green, ScalarFormat::NormalizedUInt8 },
							{ 3*size_of_in_bits<uint8_t>, Attribute::Blue, ScalarFormat::NormalizedUInt8 },
						}
					};
		}
	}
}

StructFormatInfo::StructFormatInfo(PixelImageEncoding encoding) :
	StructFormatInfo(ToStructFormat(encoding))
{
}

StructFormatInfo::operator PixelImageEncoding() const
{
	if (*this == PixelImageEncoding::B8G8R8)
		return PixelImageEncoding::B8G8R8;
	else if (*this == PixelImageEncoding::R8G8B8)
		return PixelImageEncoding::R8G8B8;
	else if (*this == PixelImageEncoding::B8G8R8A8)
		return PixelImageEncoding::B8G8R8A8;
	else if (*this == PixelImageEncoding::R8G8B8A8)
		return PixelImageEncoding::R8G8B8A8;
	else if (*this == PixelImageEncoding::A8R8G8B8)
		return PixelImageEncoding::A8R8G8B8;

	throw logic_error("Pixel Image Encoding not yet supported.");
}

optional<AttributeReference> StructFormatInfo::TryGetAttributeReference(Attribute attribute) const
{
	if (const auto field = TryGetField(attribute))
	{
		if (field->OffsetInBits % size_of_in_bits<char> != 0)
			throw invalid_argument("Internal Kros Error: AttributeReference only supports fields with integer size in bytes.");
		else
			return AttributeReference(field->OffsetInBits / size_of_in_bits<char>, field->Format);
	}
	else
		return nullopt;
}
