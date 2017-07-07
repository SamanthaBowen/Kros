#include "utf.hpp"
#include <boost/locale/boundary/index.hpp>

using namespace std;

using namespace boost::locale;
using boost::locale::boundary::segment_index;
using namespace boost::locale::utf;
using boost::optional;

using namespace Unicorn::Utils::Text;

utf8::text_iterator::text_iterator(const string *str, string::size_type codeUnitIndex) :
	mStr(str),
	mCodeUnitIndex(codeUnitIndex)
{
}

bool utf8::text_iterator::operator !=(const text_iterator &rhs) const
{
	return (mStr != rhs.mStr) || (mCodeUnitIndex != rhs.mCodeUnitIndex);
}

char32_t utf8::text_iterator::get_codepoint() const
{
	auto itr = mStr->begin() + mCodeUnitIndex;

	return utf_traits<char>::decode(itr, mStr->end());
}

utf8 utf8::text_iterator::get_character() const
{
	segment_index<string::const_iterator> segIndex(boundary::boundary_type::character, mStr->begin() + mCodeUnitIndex, mStr->end());
	const auto &segItr = segIndex.begin();

	if (segItr != segIndex.end())
		return utf8(segItr->first, segItr->second);
	else
	{
		// TODO: Error.
	}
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
					segment_index<string::const_iterator> segIndex(boundary::boundary_type::character, begin + mCodeUnitIndex, mStr->end());
					segItr = segIndex.begin();
				}
				else
				{
					segment_index<string::const_iterator> segIndex(boundary::boundary_type::character, begin, mStr->end());
					segItr = segIndex.find(begin + mCodeUnitIndex);
				}

				std::advance(segItr, amount);
				mCodeUnitIndex = segItr->begin() - begin;
			}
			break;
	}

	return *this;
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
	segment_index<string::const_iterator> segIndex(boundary::boundary_type::character, mStr->begin(), mStr->end());

	size_t i = 0;
	for (auto &seg : segIndex)
	{
		if (seg.begin() <= strItr  && strItr < seg.end())
			return i;

		++i;
	}

	return string::npos;
}

size_t utf8::text_iterator::get_line_index() const
{
	// TODO: Implement.
}

size_t utf8::text_iterator::get_linechar_index() const
{
	// TODO: Implement.
}

// TODO: Disable utf32 stuff.

utf32::text_iterator::text_iterator(const u32string *str, u32string::size_type codePointIndex) :
	mStr(str),
	mCodeUnitIndex(codePointIndex)
{
}

bool utf32::text_iterator::operator !=(const text_iterator &rhs) const
{
	return (mStr != rhs.mStr) || (mCodeUnitIndex != rhs.mCodeUnitIndex);
}

char32_t utf32::text_iterator::get_codepoint() const
{
	return (*mStr)[mCodeUnitIndex];
}

utf32 utf32::text_iterator::get_character() const
{
	/*
	segment_index<u32string::const_iterator> segIndex(boundary::boundary_type::character, mStr->begin() + mCodeUnitIndex, mStr->end());
	const auto &segItr = segIndex.begin();

	if (segItr != segIndex.end())
		return utf32(segItr->first, segItr->second);
	else
	{
		// TODO: Error.
	}
	*/
	// TODO: Implement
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
			/*
			{
				const auto &begin = mStr->begin();
				segment_index<u32string::const_iterator>::const_iterator segItr;

				if (amount >= 0)
				{
					segment_index<u32string::const_iterator> segIndex(boundary::boundary_type::character, begin + mCodeUnitIndex, mStr->end());
					segItr = segIndex.begin();
				}
				else
				{
					segment_index<u32string::const_iterator> segIndex(boundary::boundary_type::character, begin, mStr->end());
					segItr = segIndex.find(begin + mCodeUnitIndex);
				}

				std::advance(segItr, amount);
				mCodeUnitIndex = segItr->begin() - begin;
			}
			*/
			// TODO: Implement
			break;
	}

	return *this;
}

size_t utf32::text_iterator::get_codepoint_index() const
{
	return mCodeUnitIndex;
}

size_t utf32::text_iterator::get_character_index() const
{
	/*
	const auto &strItr = mStr->begin() + mCodeUnitIndex;
	segment_index<u32string::const_iterator> segIndex(boundary::boundary_type::character, mStr->begin(), mStr->end());

	size_t i = 0;
	for (auto &seg : segIndex)
	{
		if (seg.begin() <= strItr  && strItr < seg.end())
			return i;

		++i;
	}

	return string::npos;
	*/
	// TODO: Implement
}

size_t utf32::text_iterator::get_line_index() const
{
	// TODO: Implement.
}

size_t utf32::text_iterator::get_linechar_index() const
{
	// TODO: Implement.
}
