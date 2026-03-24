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

#include "utf_view.hpp"

#include <boost/locale/utf.hpp>
#include <unicode/brkiter.h>

#include "Kros/Utils/Hash/hash.hpp"

#include "detail/Icu/WrapperCodepointIterator.hpp"

using namespace std;
using namespace boost::locale::utf;

using namespace Kros::Utils;
using namespace Kros::Utils::Text;
using namespace Kros::Utils::Text::detail::Icu;

namespace
{
	icu::BreakIterator* GetIcuCharacterIterator()
	{
		static UErrorCode error = UErrorCode::U_ZERO_ERROR;
		static unique_ptr<icu::BreakIterator> sStatic(icu::BreakIterator::createCharacterInstance(icu::Locale::getRoot(), error));

		return sStatic.get();
	}

	template <typename TextIterator>
	inline auto CreateCharBreakIterator(const TextIterator &begin, const TextIterator &end)
	{
		//UErrorCode error = UErrorCode::U_ZERO_ERROR;
		//auto breakItr = icu::BreakIterator::createCharacterInstance(icu::Locale::getRoot(), error);
		auto breakItr = GetIcuCharacterIterator()->clone();
		auto wrapper = new WrapperCodepointIterator(begin, move(end));

		breakItr->adoptText(wrapper);

		return unique_ptr<icu::BreakIterator>(breakItr);
	}

	template <typename TextIterator>
	inline auto CreateLineBreakIterator(const TextIterator &begin, TextIterator &&end)
	{
		UErrorCode error = UErrorCode::U_ZERO_ERROR;
		auto breakItr = icu::BreakIterator::createLineInstance(icu::Locale::getRoot(), error);
		auto wrapper = new WrapperCodepointIterator(begin, move(end));

		breakItr->adoptText(wrapper);

		return unique_ptr<icu::BreakIterator>(breakItr);
	}
}

size_t utf8_view::text_iterator::hash_code() const
{
	return combined_hash(mStr.data(), mStr.size(), mCodeUnitIndex);
}

char32_t utf8_view::text_iterator::get_codepoint() const
{
	auto itr = mStr.begin() + mCodeUnitIndex;

	return utf_traits<char>::decode(itr, mStr.end());
}

utf8_view utf8_view::text_iterator::get_character() const
{
	// ICU
	auto icuIter = CreateCharBreakIterator(*this, text_iterator(mStr, mStr.length()));
	auto icuIndex = icuIter->next();
	text_iterator charEnd(utf8_view(), 0);

	if (icuIndex == icuIter->DONE)
		charEnd = text_iterator(mStr, mStr.length());
	else
	{
		charEnd = *this;
		charEnd.offset(segment_type::CodePoint, 1);
	}

	return utf8_view(mStr.data() + mCodeUnitIndex, charEnd.mCodeUnitIndex - mCodeUnitIndex);
}

utf8_view utf8_view::text_iterator::get_line() const
{
	auto end = text_iterator(mStr, mStr.size());

	bool breakLoop = false;
	auto lineEndItr = *this;

	if (lineEndItr == end)
		return u8"";

	while (!breakLoop)
	{
		bool foundLineBreak = false;

		switch (lineEndItr.get_codepoint())
		{
			case U'\f':
			case U'\v':
			case U'\u2028': // LS
			case U'\u2029': // PS
			case U'\u0085': // NL/NEL
			case U'\r':
			case U'\n':
				foundLineBreak = true;
				break;
			default:
				break;
		}

		if (foundLineBreak)
			break;
		else if (lineEndItr == end)
			break;
		else
			lineEndItr.offset(segment_type::CodePoint, 1);
	}

	return utf8_view(mStr.data() + mCodeUnitIndex, lineEndItr.mCodeUnitIndex - mCodeUnitIndex);
}

utf8_view::text_iterator &utf8_view::text_iterator::offset(segment_type type, ssize_t amount)
{
	switch (type)
	{
		case segment_type::CodeUnit:
			mCodeUnitIndex += amount;
			break;
		case segment_type::CodePoint:
			{
				if (amount >= 0)
				{
					const auto &begin = mStr.begin();
					const auto &end = mStr.end();
					auto itr = begin + mCodeUnitIndex;

					for (; amount > 0; --amount)
						utf_traits<char>::decode(itr, end);

					mCodeUnitIndex = itr - begin;
				}
				else
				{
					for (; amount < 0; ++amount)
					{
						while (0 < --mCodeUnitIndex && utf_traits<char>::is_trail(mStr[mCodeUnitIndex]))
							;
					}
				}
			}
			break;
		case segment_type::Character:
			{
				// ICU
				if (amount >= 0)
				{
					auto icuIter = CreateCharBreakIterator(*this, text_iterator(mStr, mStr.length()));
					auto icuIndex = icuIter->next(amount);

					if (icuIndex == icuIter->DONE)
						mCodeUnitIndex = mStr.length();
					else
						offset(segment_type::CodePoint, icuIndex);
				}
				else
				{
					auto icuIter = CreateCharBreakIterator(text_iterator(mStr, 0), text_iterator(mStr, mStr.length()));
					icuIter->isBoundary(get_codepoint_index());
					auto icuIndex = icuIter->next(amount);

					if (icuIndex == icuIter->DONE)
						mCodeUnitIndex = 0;
					else
					{
						mCodeUnitIndex = 0;
						offset(segment_type::CodePoint, icuIndex);
					}
				}
			}
			break;
		case segment_type::Line:
			{
				if (amount < 0)
				{
					offset(segment_type::Character, -get_linechar_index());

					while (amount < 0)
					{
						// Skip Past Hard Break
						offset(segment_type::Character, -1);

						// Realign
						offset(segment_type::Character, -get_linechar_index());

						++amount;
					}
				}
				else
				{
					auto end = text_iterator(mStr, mStr.size());

					while (amount > 0)
					{
						bool breakLoop = false;

						if (*this != end)
						{
							while (!breakLoop)
							{
								bool foundLineBreak = false;

								switch (get_codepoint())
								{
									case U'\f':
									case U'\v':
									case U'\u2028': // LS
									case U'\u2029': // PS
									case U'\u0085': // NL/NEL
									case U'\r':
									case U'\n':
										foundLineBreak = true;
										break;
									default:
										break;
								}

								if (foundLineBreak)
								{
									// Skip Hard Break
									offset(segment_type::Character, 1);
									break;
								}
								else if (*this == end)
									break;
								else
									offset(segment_type::CodePoint, 1);
							}
						}

						--amount;
					}
				}
			}
			break;
	}

	return *this;
}

utf8_view::text_iterator &utf8_view::text_iterator::align(segment_type type)
{
	switch (type)
	{
		case segment_type::CodeUnit:
			break;
		case segment_type::CodePoint:
			{
				while (0 < mCodeUnitIndex && utf_traits<char>::is_trail(mStr[mCodeUnitIndex]))
					--mCodeUnitIndex;
			}
			break;
		case segment_type::Character:
			{
				// ICU
				auto icuIter = CreateCharBreakIterator(text_iterator(mStr, 0), text_iterator(mStr, mStr.length()));
				size_t charIndex = get_character_index();
				if (!icuIter->isBoundary(get_codepoint_index()))
					--charIndex;
				mCodeUnitIndex = 0;
				offset(segment_type::Character, charIndex);
			}
			break;
		case segment_type::Line:
			align(segment_type::Character);
			offset(segment_type::Character, -get_linechar_index());
			break;
	}

	return *this;
}

size_t utf8_view::text_iterator::get_codeunit_index() const
{
	return mCodeUnitIndex;
}

size_t utf8_view::text_iterator::get_codepoint_index() const
{
	const auto &endCheck = mStr.begin() + mCodeUnitIndex;

	size_t i  = 0;
	for (auto itr = mStr.begin(); itr != endCheck; ++itr)
	{
		if (utf_traits<char>::is_lead(*itr))
			++i;
	}

	return i;
}

size_t utf8_view::text_iterator::get_character_index() const
{
	// ICU
	auto icuIter = CreateCharBreakIterator(text_iterator(mStr, 0), text_iterator(mStr, mStr.length()));

	auto codepointIndex = get_codepoint_index();
	size_t i = 0;
	while (icuIter->current() < codepointIndex)
	{
		++i;
		icuIter->next();
	}

	return i;
}

size_t utf8_view::text_iterator::get_line_index() const
{
	size_t lineCount = 0;
	bool waitingForLf = false;
	bool waitingForCr = false;

	if (mStr.size() == 0)
		return 0;

	if (mCodeUnitIndex > mStr.size())
		throw out_of_range("Text iterator after end (" + std::to_string(mStr.size()) + " < " + std::to_string(mCodeUnitIndex) + ")");

	for (auto itr = text_iterator(mStr, 0); itr < *this; itr.offset(segment_type::CodePoint, 1))
	{
		switch (itr.get_codepoint())
		{
			case U'\f':
			case U'\v':
			case U'\u2028': // LS
			case U'\u2029': // PS
			case U'\u0085': // NL/NEL
				++lineCount;
				waitingForCr = false;
				waitingForLf = false;
				break;
			case U'\r':
				if (waitingForCr)
					waitingForCr = false;
				else
				{
					++lineCount;
					waitingForLf = true;
				}
				break;
			case U'\n':
				if (waitingForLf)
					waitingForLf = false;
				else
				{
					++lineCount;
					waitingForCr = true;
				}
				break;
			default:
				waitingForCr = false;
				waitingForLf = false;
				break;
		}
	}

	return lineCount;
}

size_t utf8_view::text_iterator::get_linechar_index() const
{
	auto begin = text_iterator(mStr, 0);

	bool breakLoop = false;
	auto lineStartItr = *this;

	if (lineStartItr == begin)
		return 0;

	lineStartItr.offset(segment_type::CodePoint, -1);
	while (!breakLoop)
	{
		bool foundLineBreak = false;

		switch (lineStartItr.get_codepoint())
		{
			case U'\f':
			case U'\v':
			case U'\u2028': // LS
			case U'\u2029': // PS
			case U'\u0085': // NL/NEL
			case U'\r':
			case U'\n':
				foundLineBreak = true;
				break;
			default:
				break;
		}

		if (foundLineBreak)
		{
			lineStartItr.offset(segment_type::CodePoint, 1);
			break;
		}
		else if (lineStartItr == begin)
			break;
		else
			lineStartItr.offset(segment_type::CodePoint, -1);
	}

	// ICU
	auto icuIter = CreateCharBreakIterator(lineStartItr, text_iterator(mStr, mStr.length()));
	auto lineCodepointIndex = get_codepoint_index() - lineStartItr.get_codepoint_index();
	size_t i = 0;
	while (icuIter->current() < lineCodepointIndex)
	{
		++i;

		if (icuIter->next() == icuIter->DONE)
			break;
	}
	return i;
}

size_t utf8_view::length(segment_type segmentType) const
{
	switch (segmentType)
	{
		case segment_type::CodeUnit:
			return mData.size();
			break;
		case segment_type::CodePoint:
		{
			size_t i  = 0;
			for (auto itr = mData.begin(); itr != mData.end(); ++itr)
			{
				if (utf_traits<char>::is_lead(*itr))
					++i;
			}

			return i;
		}
			break;
		case segment_type::Character:
		{
			// ICU
			auto icuIter = CreateCharBreakIterator(begin(), end());
			return icuIter->last();
		}
		case segment_type::Line:
		{
			// ICU
			auto icuIter = CreateLineBreakIterator(begin(), end());
			return icuIter->last();
		}
			break;
	}

	throw invalid_argument("Internal Kros Error: Invalid Enum Value");
}
