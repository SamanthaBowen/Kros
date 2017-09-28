#include "utf.hpp"

#include <stdexcept>
#include <boost/locale.hpp>
#include <boost/locale/boundary/index.hpp>

using namespace std;

using namespace boost::locale;
using boost::locale::boundary::segment_index;
using namespace boost::locale::utf;
using boost::optional;

using namespace Unicorn::Utils::Text;

static std::locale gCUtf8Locale = boost::locale::generator().generate("C.UTF-8");

utf8::text_iterator::text_iterator(const string *str, string::size_type codeUnitIndex) :
	mStr(str),
	mCodeUnitIndex(codeUnitIndex)
{
}

bool utf8::text_iterator::operator ==(const text_iterator &rhs) const
{
	return (mStr == rhs.mStr) && (mCodeUnitIndex == rhs.mCodeUnitIndex);
}

bool utf8::text_iterator::operator !=(const text_iterator &rhs) const
{
	return (mStr != rhs.mStr) || (mCodeUnitIndex != rhs.mCodeUnitIndex);
}

bool utf8::text_iterator::operator <(const text_iterator &rhs) const
{
	return (mStr == rhs.mStr) && (mCodeUnitIndex < rhs.mCodeUnitIndex);
}

bool utf8::text_iterator::operator <=(const text_iterator &rhs) const
{
	return (mStr == rhs.mStr) && (mCodeUnitIndex <= rhs.mCodeUnitIndex);
}

char32_t utf8::text_iterator::get_codepoint() const
{
	auto itr = mStr->begin() + mCodeUnitIndex;

	return utf_traits<char>::decode(itr, mStr->end());
}

utf8 utf8::text_iterator::get_character() const
{
	segment_index<string::const_iterator> segIndex
	(
		boundary::boundary_type::character,
		mStr->begin() + mCodeUnitIndex, mStr->end(),
		gCUtf8Locale
	);

	const auto &segItr = segIndex.begin();

	if (segItr != segIndex.end())
		return utf8(segItr->first, segItr->second);
	else
		return u8"";
}

utf8 utf8::text_iterator::get_line() const
{
	auto end = text_iterator(mStr, mStr->size());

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

	return mStr->substr(mCodeUnitIndex, lineEndItr.mCodeUnitIndex - mCodeUnitIndex);
}

utf8::text_iterator &utf8::text_iterator::offset(segment_type type, ssize_t amount)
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
					const auto &begin = mStr->begin();
					const auto &end = mStr->end();
					auto itr = begin + mCodeUnitIndex;

					for (; amount > 0; --amount)
						utf_traits<char>::decode(itr, end);

					mCodeUnitIndex = itr - begin;
				}
				else
				{
					for (; amount < 0; ++amount)
					{
						while (0 < --mCodeUnitIndex && utf_traits<char>::is_trail((*mStr)[mCodeUnitIndex]))
							;
					}
				}
			}
			break;
		case segment_type::Character:
			{
				const auto &begin = mStr->begin();
				segment_index<string::const_iterator>::const_iterator segItr;

				if (amount >= 0)
				{
					segment_index<string::const_iterator> segIndex
					(
						boundary::boundary_type::character,
						begin + mCodeUnitIndex, mStr->end(),
						gCUtf8Locale);

					segItr = segIndex.begin();
					std::advance(segItr, amount);
					mCodeUnitIndex = segItr->begin() - begin;
				}
				else
				{
					segment_index<string::const_iterator> segIndex
					(
						boundary::boundary_type::character,
						begin, mStr->end(),
						gCUtf8Locale
					);

					segItr = segIndex.find(begin + mCodeUnitIndex);
					std::advance(segItr, amount);
					mCodeUnitIndex = segItr->begin() - begin;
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
					auto end = text_iterator(mStr, mStr->size());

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

utf8::text_iterator &utf8::text_iterator::align(segment_type type)
{
	switch (type)
	{
		case segment_type::CodeUnit:
			break;
		case segment_type::CodePoint:
			{
				while (0 < mCodeUnitIndex && utf_traits<char>::is_trail((*mStr)[mCodeUnitIndex]))
					--mCodeUnitIndex;
			}
			break;
		case segment_type::Character:
			{
				const auto &begin = mStr->begin();
				segment_index<string::const_iterator>::const_iterator segItr;

				segment_index<string::const_iterator> segIndex
				(
					boundary::boundary_type::character,
					begin, mStr->end(),
					gCUtf8Locale
				);

				segItr = segIndex.find(begin + mCodeUnitIndex);
				mCodeUnitIndex = segItr->begin() - begin;
			}
			break;
		case segment_type::Line:
			align(segment_type::Character);
			offset(segment_type::Character, -get_linechar_index());
			break;
	}

	return *this;
}

size_t utf8::text_iterator::get_codeunit_index() const
{
	return mCodeUnitIndex;
}

size_t utf8::text_iterator::get_codepoint_index() const
{
	const auto &endCheck = mStr->begin() + mCodeUnitIndex;

	size_t i  = 0;
	for (auto itr = mStr->begin(); itr != endCheck; ++itr)
	{
		if (utf_traits<char>::is_lead(*itr))
			++i;
	}

	return i;
}

size_t utf8::text_iterator::get_character_index() const
{
	const auto &strItr = mStr->begin() + mCodeUnitIndex;
	segment_index<string::const_iterator> segIndex(boundary::boundary_type::character, mStr->begin(), mStr->end(), gCUtf8Locale);

	size_t i = 0;
	for (auto &seg : segIndex)
	{
		if (seg.begin() <= strItr  && strItr < seg.end())
			return i;

		++i;
	}

	// If it didn't find it, it's probably at the very end.
	return i;
}

size_t utf8::text_iterator::get_line_index() const
{
	size_t lineCount = 0;
	bool waitingForLf = false;
	bool waitingForCr = false;

	if (mStr->size() == 0)
		return 0;

	if (mCodeUnitIndex > mStr->size())
		throw out_of_range("Text iterator after end (" + std::to_string(mStr->size()) + " < " + std::to_string(mCodeUnitIndex) + ")");

	for (auto itr = text_iterator(mStr, 0); itr != *this; itr.offset(segment_type::CodePoint, 1))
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

size_t utf8::text_iterator::get_linechar_index() const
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

	const auto &strItr = mStr->begin() + mCodeUnitIndex;

	segment_index<string::const_iterator> segIndex
	(
		boundary::boundary_type::character,
		mStr->begin() + lineStartItr.mCodeUnitIndex, mStr->end(),
		gCUtf8Locale
	);

	size_t i = 0;
	for (auto &seg : segIndex)
	{
		if (seg.begin() <= strItr  && strItr < seg.end())
			return i;

		++i;
	}

	// If it didn't find it, it's probably at the very end.
	return i;
}

size_t utf8::length(segment_type segmentType) const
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
			segment_index<string::const_iterator> segIndex
			(
				boundary::boundary_type::character,
				mData.begin(), mData.end(), gCUtf8Locale
			);

			size_t count = std::distance(segIndex.begin(), segIndex.end());
			return count;
		}
		case segment_type::Line:
		{
			segment_index<string::const_iterator> segIndex
			(
				boundary::boundary_type::line,
				mData.begin(), mData.end(),
				boundary::line_hard,
				gCUtf8Locale
			);

			size_t count = std::distance(segIndex.begin(), segIndex.end());
			return count;
		}
			break;
	}
}

utf8 utf8::substr(const text_iterator &first, const text_iterator &last) const
{
	return mData.substr(first.mCodeUnitIndex, last.mCodeUnitIndex - first.mCodeUnitIndex);
}

utf8::text_iterator utf8::insert(const text_iterator &itr, const utf8 &text)
{
	auto insertResult = mData.insert(mData.begin() + itr.mCodeUnitIndex, text.mData.begin(), text.mData.end());

	return text_iterator(&mData, insertResult - mData.begin());
}

utf8::text_iterator utf8::erase(const text_iterator &first, const text_iterator &last)
{
	auto beginBeforeErase = mData.begin();
	auto eraseResult = mData.erase(beginBeforeErase + first.mCodeUnitIndex, beginBeforeErase + last.mCodeUnitIndex);

	return text_iterator(&mData, eraseResult - mData.begin());
}

// TODO: Implement utf32::text_iterator with ICU or whatever.

utf32::text_iterator::text_iterator(const u32string *str, u32string::size_type codePointIndex) :
	mStr(str),
	mCodeUnitIndex(codePointIndex)
{
}

bool utf32::text_iterator::operator ==(const text_iterator &rhs) const
{
	return (mStr == rhs.mStr) && (mCodeUnitIndex == rhs.mCodeUnitIndex);
}

bool utf32::text_iterator::operator !=(const text_iterator &rhs) const
{
	return (mStr != rhs.mStr) || (mCodeUnitIndex != rhs.mCodeUnitIndex);
}

bool utf32::text_iterator::operator <(const text_iterator &rhs) const
{
	return (mStr == rhs.mStr) && (mCodeUnitIndex < rhs.mCodeUnitIndex);
}

bool utf32::text_iterator::operator <=(const text_iterator &rhs) const
{
	return (mStr == rhs.mStr) && (mCodeUnitIndex <= rhs.mCodeUnitIndex);
}

char32_t utf32::text_iterator::get_codepoint() const
{
	return (*mStr)[mCodeUnitIndex];
}

utf32 utf32::text_iterator::get_character() const
{
	// TODO: Implement

	throw logic_error("utf32::text_iterator Not Implemented! Sorry!");
}

utf32 utf32::text_iterator::get_line() const
{
	auto end = text_iterator(mStr, mStr->size());

	bool breakLoop = false;
	auto lineEndItr = *this;

	if (lineEndItr == end)
		return U"";

	lineEndItr.offset(segment_type::CodePoint, 1);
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

	return mStr->substr(mCodeUnitIndex, lineEndItr.mCodeUnitIndex - mCodeUnitIndex);
}

utf32::text_iterator &utf32::text_iterator::offset(segment_type type, ssize_t amount)
{
	switch (type)
	{
		case segment_type::CodeUnit:
		case segment_type::CodePoint:
			mCodeUnitIndex += amount;
			break;
		case segment_type::Character:
			// TODO: Implement
			throw logic_error("utf32::text_iterator Not Implemented! Sorry!");
			break;
		case segment_type::Line:
			// TODO: Implement
			throw logic_error("utf32::text_iterator Not Implemented! Sorry!");
			break;
	}

	return *this;
}

utf32::text_iterator &utf32::text_iterator::align(segment_type type)
{
	switch (type)
	{
		case segment_type::CodeUnit:
		case segment_type::CodePoint:
			break;
		case segment_type::Character:
			// TODO: Implement
			throw logic_error("utf32::text_iterator Not Implemented! Sorry!");
			break;
		case segment_type::Line:
			align(segment_type::Character);
			offset(segment_type::Character, -get_linechar_index());
			break;
	}

	return *this;
}

size_t utf32::text_iterator::get_codeunit_index() const
{
	return mCodeUnitIndex;
}

size_t utf32::text_iterator::get_codepoint_index() const
{
	return mCodeUnitIndex;
}

size_t utf32::text_iterator::get_character_index() const
{
	// TODO: Implement

	throw logic_error("utf32::text_iterator Not Implemented! Sorry!");
}

size_t utf32::text_iterator::get_line_index() const
{
	size_t lineCount = 0;
	bool waitingForLf = false;
	bool waitingForCr = false;

	if (mStr->size() == 0)
		return 0;

	for (auto itr = text_iterator(mStr, 0); itr != *this; itr.offset(segment_type::CodePoint, 1))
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

size_t utf32::text_iterator::get_linechar_index() const
{
	// TODO: Implement.

	throw logic_error("utf32::text_iterator Not Implemented! Sorry!");
}

size_t utf32::length(segment_type segmentType) const
{
	switch (segmentType)
	{
		case segment_type::CodeUnit:
		case segment_type::CodePoint:
			return mData.size();
			break;
		case segment_type::Character:
		{
			// HACK: Switch to ICU.
			return utf8(*this).length(segment_type::Character);
		}
		case segment_type::Line:
		{
			// HACK: Switch to ICU.
			return utf8(*this).length(segment_type::Line);
		}
			break;
	}
}

utf32 utf32::substr(const text_iterator &first, const text_iterator &last) const
{
	return mData.substr(first.mCodeUnitIndex, last.mCodeUnitIndex - first.mCodeUnitIndex);
}

utf32::text_iterator utf32::insert(const text_iterator &itr, const utf32 &text)
{
	auto insertResult = mData.insert(mData.begin() + itr.mCodeUnitIndex, text.mData.begin(), text.mData.end());

	return text_iterator(&mData, insertResult - mData.begin());
}

utf32::text_iterator utf32::erase(const text_iterator &first, const text_iterator &last)
{
	auto beginBeforeErase = mData.begin();
	auto eraseResult = mData.erase(beginBeforeErase + first.mCodeUnitIndex, beginBeforeErase + last.mCodeUnitIndex);

	return text_iterator(&mData, eraseResult - mData.begin());
}
