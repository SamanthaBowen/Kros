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
