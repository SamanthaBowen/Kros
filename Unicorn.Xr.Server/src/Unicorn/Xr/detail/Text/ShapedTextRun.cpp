#include "ShapedTextRun.hpp"

using namespace std;
using namespace Unicorn::Utils::Text;;
using namespace Unicorn::Xr::detail::Text;

using Ogre::RealRect;
using Ogre::Vector2;

ShapedTextRun::ShapedTextRun(utf32::text_iterator begin, utf32::text_iterator end) :
	mText(begin, end),
	mPen(0.0, 0.0),
	mRectangle(0.0, 0.0, 0.0, 0.0)
{
}

const pair<utf32::text_iterator, utf32::text_iterator> &ShapedTextRun::GetTextRange() const
{
	return mText;
}

const vector<GlyphPlacement> &ShapedTextRun::GetGlyphs() const
{
	return mGlyphs;
}

size_t ShapedTextRun::GetVisibleGlyphCount() const
{
	size_t visibleGlyphCount = 0;

	for (const auto &glyph : mGlyphs)
	{
		if (glyph.GetGlyph().GetIsVisible())
			++visibleGlyphCount;
	}

	return visibleGlyphCount;
}

size_t ShapedTextRun::GetCharacterGlyphIndex(const utf32::text_iterator &textPosition) const
{
	auto charPosition = textPosition;
	charPosition.align(segment_type::Character);

	size_t glyphCannidateIndex = -1;
	utf32::text_iterator glyphCannidatePosition;

	for (size_t i = 0; i < mGlyphs.size(); ++i)
	{
		const auto glyphPosition = mGlyphs[i].GetTextPosition();

		if (glyphPosition.is_aligned(segment_type::Character))
		{
			if (charPosition <= glyphPosition)
			{
				if ((glyphCannidateIndex == -1) or (glyphPosition < glyphCannidatePosition))
				{
					glyphCannidateIndex = i;
					glyphCannidatePosition = glyphPosition;
				}
			}
		}
	}

	return glyphCannidateIndex;
}

size_t ShapedTextRun::GetCharacterGlyphCharCount(size_t glyphIndex) const
{
	size_t charCount = 1;

	for
	(
		auto charPosition = mGlyphs[glyphIndex].GetTextPosition();
		charPosition < mText.second;
		charPosition.offset(segment_type::Character)
	)
	{
		if (GetCharacterGlyphIndex(charPosition) == glyphIndex)
			++charCount;
		else
			break;
	}

	return charCount;
}

Vector2 ShapedTextRun::GetCaretPosition(const utf32::text_iterator &textPosition) const
{
	const size_t glyphIndex = GetCharacterGlyphIndex(textPosition);
	const auto &glyph = mGlyphs[glyphIndex];

	const auto factor =
		double(textPosition.get_distance(glyph.GetTextPosition(), segment_type::Character))/
		double(GetCharacterGlyphCharCount(glyphIndex));

	return
		glyph.GetPosition() + (factor * glyph.GetAdvance());
}

RealRect ShapedTextRun::GetRectangle() const
{
	return mRectangle;
}

void ShapedTextRun::AppendGlyph(utf32::text_iterator textPosition, Glyph glyph, Vector2 offset, Vector2 advance)
{
	const auto position = mPen;
	const auto offsetPositoon = position + offset;
	const auto advancedPen = mPen + advance;

	mRectangle.left = min({ mRectangle.left, offsetPositoon.x, advancedPen.x });
	mRectangle.right = max({ mRectangle.right, offsetPositoon.x, advancedPen.x });
	mRectangle.bottom = min({ mRectangle.bottom, offsetPositoon.y, advancedPen.y });
	mRectangle.top = max({ mRectangle.top, offsetPositoon.y, advancedPen.y });

	mPen = advancedPen;
	mGlyphs.emplace_back(textPosition, glyph, position, offset, advance);
}
