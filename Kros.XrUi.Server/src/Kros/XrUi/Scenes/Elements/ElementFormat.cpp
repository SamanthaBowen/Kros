#include "ElementFormat.hpp"

#include <Kros/Utils/size_of.hpp>
#include <Kros/Utils/Math/Functions.hpp>

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Utils::Math;
using namespace Kros::Aux::Media::Video;
using namespace Kros::XrUi::Scenes;

ElementFormat::ElementFormat(size_t size, vector<ElementFormatField> fields) :
	mSize(size),
	mFields(move(fields))
{
	size_t endInBits = 0;

	for (const auto &field : mFields)
		endInBits = max(endInBits, field.OffsetInBits + field.GetSizeInBits());
	
	if ((8 * mSize / sizeof(uint8_t)) < endInBits)
		throw invalid_argument("Fields do not all fit in element.");
}

ElementFormat::ElementFormat(vector<ElementFormatField> fields) :
	mFields(move(fields))
{
	size_t endInBits = 0;

	for (const auto &field : mFields)
		endInBits = max(endInBits, field.OffsetInBits + field.GetSizeInBits());

	mSize = divide_round_away_from_zero(endInBits * sizeof(uint8_t), 8);
}

namespace
{
	ElementFormat ToElementFormat(PixelImageEncoding encoding)
	{
		switch (encoding)
		{
			case PixelImageEncoding::B8G8R8:
				return
					ElementFormat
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
					ElementFormat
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
					ElementFormat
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
					ElementFormat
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
					ElementFormat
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

ElementFormat::ElementFormat(PixelImageEncoding encoding) :
	ElementFormat(ToElementFormat(encoding))
{
}

ElementFormat::operator PixelImageEncoding() const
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
