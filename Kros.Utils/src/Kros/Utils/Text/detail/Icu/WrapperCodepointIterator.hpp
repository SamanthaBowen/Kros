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

#ifndef Kros_Utils_Text_detail_Icu_WrapperCodepointIterator_hpp
#define Kros_Utils_Text_detail_Icu_WrapperCodepointIterator_hpp

#include <unicode/chariter.h>
#include <Kros/Utils/Hash/hash.hpp>
#include <Kros/Utils/Text/segment_type.hpp>

namespace Kros::Utils::Text::detail::Icu
{
	template <typename TextIterator>
	class WrapperCodepointIterator :
		public icu::CharacterIterator
	{
		public:
			WrapperCodepointIterator(const WrapperCodepointIterator &obj);
			WrapperCodepointIterator(WrapperCodepointIterator &&obj);
			WrapperCodepointIterator(const TextIterator &innerBegin, const TextIterator &innerEnd);

			virtual bool operator==(const icu::ForwardCharacterIterator &other) const override;
			virtual int32_t hashCode() const override;
			virtual WrapperCodepointIterator *clone() const override;
			virtual UClassID getDynamicClassID() const override;

			virtual UChar32 first32() override;
			virtual UChar32 last32() override;
			virtual UChar32 setIndex32(int32_t index) override;
			virtual UChar32 current32() const override;
			virtual UChar32 next32() override;
			virtual UChar32 next32PostInc() override;
			virtual UChar32 previous32() override;
			virtual UBool hasNext() override;
			virtual UBool hasPrevious() override;
			virtual int32_t move32(int32_t delta, icu::CharacterIterator::EOrigin origin) override;
			virtual void getText(icu::UnicodeString &result) override;

			virtual char16_t first() override;
			virtual char16_t last() override;
			virtual char16_t setIndex(int32_t index) override;
			virtual char16_t current() const override;
			virtual char16_t next() override;
			virtual char16_t nextPostInc() override;
			virtual char16_t previous() override;
			virtual int32_t move(int32_t delta, icu::CharacterIterator::EOrigin origin) override;
		private:
			struct DummyType {};
			static DummyType Dummy;

			TextIterator mInnerBegin;
			TextIterator mInnerEnd;
			TextIterator mInnerCurrent;
	};

	template <typename TextIterator>
	WrapperCodepointIterator(const TextIterator &, const TextIterator &) -> WrapperCodepointIterator<TextIterator>;

	template <typename TextIterator>
	typename WrapperCodepointIterator<TextIterator>::DummyType WrapperCodepointIterator<TextIterator>::Dummy;

	template <typename TextIterator>
	WrapperCodepointIterator<TextIterator>::WrapperCodepointIterator(const WrapperCodepointIterator &obj) :
		CharacterIterator(obj),
		mInnerBegin(obj.mInnerBegin),
		mInnerEnd(obj.mInnerEnd),
		mInnerCurrent(obj.mInnerCurrent)
	{
	}

	template <typename TextIterator>
	WrapperCodepointIterator<TextIterator>::WrapperCodepointIterator(WrapperCodepointIterator &&obj) :
		CharacterIterator(obj),
		mInnerCurrent(std::move(obj.mInnerCurrent)),
		mInnerBegin(std::move(obj.mInnerBegin)),
		mInnerEnd(std::move(obj.mInnerEnd))
	{
	}

	template <typename TextIterator>
	WrapperCodepointIterator<TextIterator>::WrapperCodepointIterator
	(
		const TextIterator &innerBegin,
		const TextIterator &innerEnd
	) :
		CharacterIterator
		(
			innerEnd.get_codepoint_index() - innerBegin.get_codepoint_index(),
			0,
			innerEnd.get_codepoint_index() - innerBegin.get_codepoint_index(),
			0
		),
		mInnerBegin(innerBegin),
		mInnerEnd(innerEnd),
		mInnerCurrent(innerBegin)
	{
	}

	template <typename TextIterator>
	bool WrapperCodepointIterator<TextIterator>::operator==(const icu::ForwardCharacterIterator &other) const
	{
		if (auto otherWci = dynamic_cast<const WrapperCodepointIterator *>(&other))
		{
			return
				(textLength == otherWci->textLength) &&
				(begin == otherWci->begin) &&
				(end == otherWci->end) &&
				(pos == otherWci->pos) &&
				(mInnerBegin == otherWci->mInnerBegin) &&
				(mInnerEnd == otherWci->mInnerEnd);
		}
		else
			return false;
	}

	template <typename TextIterator>
	int32_t WrapperCodepointIterator<TextIterator>::hashCode() const
	{
		return combined_hash(mInnerCurrent, mInnerBegin, mInnerEnd);
	}

	template <typename TextIterator>
	WrapperCodepointIterator<TextIterator> *WrapperCodepointIterator<TextIterator>::clone() const
	{
		return new WrapperCodepointIterator(*this);
	}

	template <typename TextIterator>
	UClassID WrapperCodepointIterator<TextIterator>::getDynamicClassID() const
	{
		return &WrapperCodepointIterator<TextIterator>::Dummy;
	}

	template <typename TextIterator>
	inline UChar32 WrapperCodepointIterator<TextIterator>::first32()
	{
		return setIndex32(begin);
	}

	template <typename TextIterator>
	inline UChar32 WrapperCodepointIterator<TextIterator>::last32()
	{
		return setIndex32(end - 1);
	}

	template <typename TextIterator>
	inline UChar32 WrapperCodepointIterator<TextIterator>::setIndex32(int32_t index)
	{
		mInnerCurrent.offset(segment_type::CodePoint, index - pos);
		pos = index;
		return current32();
	}

	template <typename TextIterator>
	inline UChar32 WrapperCodepointIterator<TextIterator>::current32() const
	{
		return mInnerCurrent.get_codepoint();
	}

	template <typename TextIterator>
	inline UChar32 WrapperCodepointIterator<TextIterator>::previous32()
	{
		if (pos <= begin)
			return icu::CharacterIterator::DONE;
		else
		{
			mInnerCurrent.offset(segment_type::CodePoint, -1);
			--pos;
			return current32();
		}
	}

	template <typename TextIterator>
	inline UChar32 WrapperCodepointIterator<TextIterator>::next32()
	{
		if (end - 1 <= pos)
			return icu::CharacterIterator::DONE;
		else
		{
			mInnerCurrent.offset(segment_type::CodePoint, 1);
			++pos;
			return current32();
		}
	}

	template <typename TextIterator>
	inline UChar32 WrapperCodepointIterator<TextIterator>::next32PostInc()
	{
		if (pos < end)
		{
			UChar32 result = current32();
			mInnerCurrent.offset(segment_type::CodePoint, 1);
			++pos;
			return result;
		}
		else
			return icu::CharacterIterator::DONE;
	}

	template <typename TextIterator>
	inline UBool WrapperCodepointIterator<TextIterator>::hasPrevious()
	{
		return (begin < pos);
	}

	template <typename TextIterator>
	inline UBool WrapperCodepointIterator<TextIterator>::hasNext()
	{
		return (pos < end - 1);
	}

	template <typename TextIterator>
	inline int32_t WrapperCodepointIterator<TextIterator>::move32(int32_t delta, icu::CharacterIterator::EOrigin origin)
	{
		switch (origin)
		{
			case icu::CharacterIterator::EOrigin::kCurrent:
				mInnerCurrent.offset(segment_type::CodePoint, delta);
				return pos = pos + delta;
			case icu::CharacterIterator::EOrigin::kStart:
				mInnerCurrent = mInnerBegin;
				mInnerCurrent.offset(segment_type::CodePoint, delta);
				return pos = begin + delta;
			case icu::CharacterIterator::EOrigin::kEnd:
				mInnerCurrent = mInnerEnd;
				mInnerCurrent.offset(segment_type::CodePoint, delta);
				return pos = end + delta;
		}

		throw std::invalid_argument("Internal Kros Error: Invalid Enum Value");
	}

	template <typename TextIterator>
	void WrapperCodepointIterator<TextIterator>::getText(icu::UnicodeString &result)
	{
		auto length = end - begin;
		std::unique_ptr<char32_t[]> utf32 = std::unique_ptr<char32_t[]>(new char32_t[length]);
		auto innerCurrent = mInnerBegin;

		for (size_t i = 0; i < length; ++i)
		{
			utf32[i] = innerCurrent.get_codepoint();
			innerCurrent.offset(segment_type::CodePoint, 1);
		}

		result = icu::UnicodeString::fromUTF32((const UChar32 *)(utf32.get()), length);
	}

	template <typename TextIterator>
	char16_t WrapperCodepointIterator<TextIterator>::first()
	{
		throw std::logic_error("Internal Kros Error: ICU is obsessed with UTF-16.");
	}

	template <typename TextIterator>
	char16_t WrapperCodepointIterator<TextIterator>::last()
	{
		throw std::logic_error("Internal Kros Error: ICU is obsessed with UTF-16.");
	}

	template <typename TextIterator>
	char16_t WrapperCodepointIterator<TextIterator>::setIndex(int32_t index)
	{
		//throw std::logic_error("Internal Kros Error: ICU is obsessed with UTF-16.");
		return char16_t(setIndex32(index));
	}

	template <typename TextIterator>
	char16_t WrapperCodepointIterator<TextIterator>::current() const
	{
		throw std::logic_error("Internal Kros Error: ICU is obsessed with UTF-16.");
	}

	template <typename TextIterator>
	char16_t WrapperCodepointIterator<TextIterator>::next()
	{
		throw std::logic_error("Internal Kros Error: ICU is obsessed with UTF-16.");
	}

	template <typename TextIterator>
	char16_t WrapperCodepointIterator<TextIterator>::nextPostInc()
	{
		//throw std::logic_error("Internal Kros Error: ICU is obsessed with UTF-16.");
		return char16_t(next32PostInc());
	}

	template <typename TextIterator>
	char16_t WrapperCodepointIterator<TextIterator>::previous()
	{
		throw std::logic_error("Internal Kros Error: ICU is obsessed with UTF-16.");
	}

	template <typename TextIterator>
	int32_t WrapperCodepointIterator<TextIterator>::move(int32_t delta, icu::CharacterIterator::EOrigin origin)
	{
		throw std::logic_error("Internal Kros Error: ICU is obsessed with UTF-16.");
	}
}

#endif
