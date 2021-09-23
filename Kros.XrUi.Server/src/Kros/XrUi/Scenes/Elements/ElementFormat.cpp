#include "ElementFormat.hpp"

#include <Kros/Utils/Math/Functions.hpp>

using namespace std;
using namespace Kros::Utils::Math;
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
