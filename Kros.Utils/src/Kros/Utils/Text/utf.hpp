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

#ifndef Kros_Utils_Text_utf_hpp
#define Kros_Utils_Text_utf_hpp

#include <config.hpp>

#include <locale>
#include <string>

#include <boost/locale/encoding_utf.hpp>
#include <boost/locale/utf.hpp>
#include <boost/optional/optional.hpp>

#include "segment_type.hpp"
#include "utf_view.hpp"
#include "detail/text_base.hpp"

// TODO: Move all text stuff from Utils::Text to just Utils.

namespace Kros::Utils::Text
{
	class utf8;
	class utf16;
	class utf32;

	// TODO: utf8_view, utf16_view, and utf32_view?

	/*!
		\ingroup Kros_Cpp_Utils
		\brief An explicitly UTF-8 string that can be implicitly converted to other encodings.

		This is the recommended type for all basic text throughout library APIs and program usage.
	*/
	class utf8 :
		public detail::text_base<char>
	{
		friend class utf16;
		friend class utf32;

		friend utf8 operator +(const utf8& lhs, const utf8& rhs);
		friend utf8 operator +(const utf8& lhs, utf8_view rhs);
		friend utf8 operator +(const utf8& lhs, const char8_t* rhs);
		friend utf8 operator +(const utf8& lhs, const char* rhs);
		friend utf8 operator +(const utf8& lhs, char8_t rhs);
		friend utf8 operator +(const utf8& lhs, char rhs);
		friend utf8 operator +(utf8_view lhs, const utf8& rhs);
		friend utf8 operator +(const std::string& lhs, const utf8& rhs);
		friend utf8 operator +(const char8_t* lhs, const utf8& rhs);
		friend utf8 operator +(const char* lhs, const utf8& rhs);
		friend utf8 operator +(char8_t lhs, const utf8& rhs);
		friend utf8 operator +(char lhs, const utf8& rhs);

		public:
			class text_iterator
			{
				friend class utf8;

				public:
					bool operator ==(const text_iterator &rhs) const;
					bool operator !=(const text_iterator &rhs) const;
					bool operator <(const text_iterator &rhs) const;
					bool operator <=(const text_iterator &rhs) const;

					size_t hash_code() const;

					char32_t get_codepoint() const;		//!< The current codepoint at this text iterator.
					utf8_view get_character() const;	//!< The current character at this text iterator.
					utf8_view get_line() const;			//!< The current line of text at this text iterator.

					//! \brief Offset this iterator by the given segment type and segment count.
					text_iterator &offset(segment_type type, ssize_t amount);

					//! \brief Align this iterator to the begining of the current segment of the given type.
					text_iterator &align(segment_type type);

					size_t get_codeunit_index() const;	//!< The codeunit index of this text iterator.
					size_t get_codepoint_index() const;	//!< The codepoint index of this text iterator.
					size_t get_character_index() const;	//!< The character index of this text iterator.
					size_t get_line_index() const;		//!< The line index of this text iterator.
					size_t get_linechar_index() const;	//!< The character index within the current line of this text iterator.
				private:
					const std::string *mStr;
					std::string::size_type mCodeUnitIndex;

					text_iterator(const std::string *str, std::u8string::size_type codeUnitIndex);
			};

			utf8() = default;
			utf8(const utf8 &obj) = default;
			utf8(utf8 &&obj) = default;

			utf8(utf8_view other);					//!< Copy Construct from UTF-8 String View
			utf8(const utf16 &u16);					//!< Implicit Convert from UTF-16
			utf8(const utf32 &u32);					//!< Implicit Convert from UTF-32
			utf8(const utf8::text_iterator& begin, const utf8::text_iterator& end);

			// char8_t
			utf8(std::initializer_list<char8_t> l);
			utf8(const char8_t* s, size_t count);
			utf8(const char8_t* s);

			// char
			utf8(const std::string &data);			//!< Copy Construct from Basic char8_t String (assumes each char8_t is a UTF-8 code unit)
			utf8(std::string &&data);				//!< Move Construct from Basic char8_t String (assumes each char8_t is a UTF-8 code unit)
			utf8(std::initializer_list<char> l);
			utf8(const char* s, size_t count);
			utf8(const char* s);

			//! \brief Construct or implicit cast from null-terminated UTF-8 string literal.
			template <size_t N>
			utf8(const char8_t (&data)[N]);

			//! \brief Construct or implicit cast from null-terminated string literal.
			template <size_t N>
			utf8(const char (&data)[N]);

			template <typename Itr>
			utf8(Itr first, Itr last);

			operator utf8_view() const;

			utf8& operator =(const utf8 &rhs) = default;
			utf8& operator =(utf8 &&rhs) = default;
			
			inline utf8& operator =(utf8_view rhs)
			{
				mData = rhs.mData;
				return *this;
			}

			inline utf8& operator =(const std::string& rhs)
			{
				mData = rhs;
				return *this;
			}

			inline utf8& operator =(std::string&& rhs)
			{
				mData = std::move(rhs);
				return *this;
			}

			template <size_t N>
			inline utf8& operator =(const char (&data)[N])
			{
				mData = data;
				return *this;
			}

			inline utf8& operator =(const char* data)
			{
				mData = data;
				return *this;
			}

			utf8& operator +=(utf8_view rhs);

			inline bool operator ==(const utf8& rhs) const
			{
				return mData == rhs.mData;
			}

			inline bool operator ==(utf8_view rhs) const
			{
				return mData == rhs.mData;
			}

			inline bool operator ==(std::string_view rhs) const
			{
				return mData == rhs;
			}

			template <size_t N>
			inline bool operator ==(const char8_t (&data)[N]) const
			{
				return mData == reinterpret_cast<const char(&)[N]>(data);
			}

			template <size_t N>
			inline bool operator ==(const char (&data)[N]) const
			{
				return mData == data;
			}

			inline bool operator !=(const utf8& rhs) const
			{
				return mData != rhs.mData;
			}

			inline bool operator !=(utf8_view rhs) const
			{
				return mData != rhs.mData;
			}

			inline bool operator !=(std::string_view rhs) const
			{
				return mData != rhs;
			}

			template <size_t N>
			inline bool operator !=(const char8_t (&data)[N]) const
			{
				return mData != reinterpret_cast<const char(&)[N]>(data);
			}

			template <size_t N>
			inline bool operator !=(const char (&data)[N]) const
			{
				return mData != data;
			}

			size_t length(segment_type segmentType) const;	//!< Get the number of segments of the given segment type.
			text_iterator begin() const;
			text_iterator end() const;
			utf8 substr(const text_iterator &first, const text_iterator &last) const;
			text_iterator insert(const text_iterator &itr, const utf8 &text);
			text_iterator erase(const text_iterator &first, const text_iterator &last);

			// c_str alternative for classic char C strings.
			inline const char* char_c_str() const
			{
				return reinterpret_cast<const char*>(c_str());
			}
	};

	/*!
		\brief An explicitly UTF-16 string that can be implicitly converted to other encodings.

		This type should be avoided unless interacting with a system that uses UTF-16 as its native encoding (e.g. CLI).
	*/
	class utf16 :
		public detail::text_base<char16_t>
	{
		friend class utf8;

		friend utf16 operator +(const utf16 &lhs, const utf16 &rhs);
		friend utf16 operator +(const utf16 &lhs, const char16_t *rhs);
		friend utf16 operator +(const utf16 &lhs, char16_t rhs);
		friend utf16 operator +(const char16_t *lhs, const utf16 &rhs);
		friend utf16 operator +(char16_t lhs, const utf16 &rhs);
		friend utf16 &operator +=(utf16 &lhs, const utf16 &rhs);
		friend utf16 &operator +=(utf16 &lhs, const char16_t *rhs);

		public:
			class text_iterator
			{
				friend class utf16;

				public:
					bool operator ==(const text_iterator &rhs) const;
					bool operator !=(const text_iterator &rhs) const;
					bool operator <(const text_iterator &rhs) const;
					bool operator <=(const text_iterator &rhs) const;

					size_t hash_code() const;

					char32_t get_codepoint() const;		//!< The current codepoint at this text iterator.
					utf16_view get_character() const;	//!< The current character at this text iterator.
					utf16_view get_line() const;		//!< The current line of text at this text iterator.

					text_iterator &offset(segment_type type, ssize_t amount);
					text_iterator &align(segment_type type);

					size_t get_codeunit_index() const;	//!< The codeunit index of this text iterator.
					size_t get_codepoint_index() const;	//!< The codepoint index of this text iterator.
					size_t get_character_index() const;	//!< The character index of this text iterator.
					size_t get_line_index() const;		//!< The line index of this text iterator.
					size_t get_linechar_index() const;	//!< The character index within the current line of this text iterator.
				private:
					const std::u16string *mStr;
					std::u16string::size_type mCodeUnitIndex;

					text_iterator(const std::u16string *str, std::u16string::size_type codeUnitIndex);
			};

			template <size_t N>
			utf16(const char16_t (&data)[N]) :
				text_base(data)
			{
			}

			template <typename Itr>
			utf16(Itr first, Itr last) :
				text_base(first, last)
			{
			}

			utf16() = default;
			utf16(const utf16 &obj) = default;
			utf16(utf16 &&obj) = default;

			utf16(const utf16_view &other);			//!< \brief Copy Construct from UTF-16 String View
			utf16(const std::u16string_view &data);	//!< \brief Copy Construct from Basic char16_t String View (assumes each char16_t is a UTF-16 code unit)
			utf16(const std::u16string &data);		//!< \brief Copy Construct from Basic char16_t String (assumes each char16_t is a UTF-16 code unit)
			utf16(std::u16string &&data);			//!< \brief Move Construct from Basic char16_t String (assumes each char16_t is a UTF-16 code unit)
			utf16(const utf8 &u8);					//!< \brief Implicit Convert from UTF-16
			utf16(std::initializer_list<char16_t> l);
			utf16(const char16_t *s, size_t count);
			utf16(const char16_t *s);
			utf16(const utf16::text_iterator &begin, const utf16::text_iterator &end);
			utf16(utf16::text_iterator &&begin, utf16::text_iterator &&end);

			operator utf16_view() const;

			utf16& operator =(const utf16 &rhs) = default;
			utf16& operator =(utf16 &&rhs) = default;

			size_t length(segment_type segmentType) const;
			text_iterator begin() const;
			text_iterator end() const;
			utf16 substr(const text_iterator &first, const text_iterator &last) const;
			text_iterator insert(const text_iterator &itr, const utf16 &text);
			text_iterator erase(const text_iterator &first, const text_iterator &last);
	};

	/*!
		\brief An explicitly UTF-32 string that can be implicitly converted to other encodings.

		This type should be avoided in favor of utf8.
	*/
	class utf32 :
		public detail::text_base<char32_t>
	{
		friend class utf8;

		friend utf32 operator +(const utf32 &lhs, const utf32 &rhs);
		friend utf32 operator +(const utf32 &lhs, const char32_t *rhs);
		friend utf32 operator +(const utf32 &lhs, char32_t rhs);
		friend utf32 operator +(const char32_t *lhs, const utf32 &rhs);
		friend utf32 operator +(char32_t lhs, const utf32 &rhs);
		friend utf32 &operator +=(utf32 &lhs, const utf32 &rhs);
		friend utf32 &operator +=(utf32 &lhs, const char32_t *rhs);

		public:
			class text_iterator
			{
				friend class utf32;

				public:
					text_iterator();

					bool operator ==(const text_iterator &rhs) const;
					bool operator !=(const text_iterator &rhs) const;
					bool operator <(const text_iterator &rhs) const;
					bool operator <=(const text_iterator &rhs) const;

					size_t hash_code() const;

					// TODO: text_distance type? utf*_view.get_count(segment_type)?
					size_t get_distance(const text_iterator &rhs, segment_type type) const;
					bool is_aligned(segment_type type) const;
					char32_t get_codepoint() const;		//!< The current codepoint at this text iterator.
					utf32_view get_character() const;	//!< The current character at this text iterator.
					utf32_view get_line() const;		//!< The current line of text at this text iterator.

					text_iterator &offset(segment_type type, ssize_t amount = 1);
					text_iterator &align(segment_type type);

					/*!
						\brief The codeunit index of this text iterator, which for UTF-32 is the same as the codepoint index.
					*/
					size_t get_codeunit_index() const;

					size_t get_codepoint_index() const;	//!< The codepoint index of this text iterator.
					size_t get_character_index() const;	//!< The character index of this text iterator.
					size_t get_line_index() const;		//!< The line index of this text iterator.
					size_t get_linechar_index() const;	//!< The character index within the current line of this text iterator.
				private:
					const std::u32string *mStr;
					std::u32string::size_type mCodeUnitIndex;

					text_iterator(const std::u32string *str, std::u32string::size_type codeUnitIndex);
			};

			template <size_t N>
			utf32(const char32_t (&data)[N]) :
				text_base(data)
			{
			}

			template <typename Itr>
			utf32(Itr first, Itr last) :
				text_base(first, last)
			{
			}

			utf32() = default;
			utf32(const utf32 &obj) = default;
			utf32(utf32 &&obj) = default;

			utf32(const utf32_view &other);			//!< \brief Copy Construct from UTF-32 String View
			utf32(const std::u32string_view &data);	//!< \brief Move Construct from Basic char32_t String View (assumes each char32_t is a UTF-32 code unit)
			utf32(const std::u32string &data);		//!< \brief Move Construct from Basic char32_t String (assumes each char32_t is a UTF-32 code unit)
			utf32(std::u32string &&data);			//!< \brief Move Construct from Basic char32_t String (assumes each char32_t is a UTF-32 code unit)
			utf32(const utf8 &u8);					//!< \brief Implicit Convert from UTF-8
			utf32(std::initializer_list<char32_t> l);
			utf32(const char32_t *s, size_t count);
			utf32(const char32_t *s);
			utf32(const utf32::text_iterator &begin, const utf32::text_iterator &end);
			utf32(utf32::text_iterator &&begin, utf32::text_iterator &&end);

			operator utf32_view() const;

			utf32& operator =(const utf32 &rhs) = default;
			utf32& operator =(utf32 &&rhs) = default;

			size_t length(segment_type segmentType) const;
			text_iterator begin() const;
			text_iterator end() const;
			utf32 substr(const text_iterator &first, const text_iterator &last) const;
			text_iterator insert(const text_iterator &itr, const utf32 &text);
			text_iterator erase(const text_iterator &first, const text_iterator &last);
	};

	inline utf32::text_iterator::text_iterator() :
		mStr(nullptr),
		mCodeUnitIndex()
	{
	}

	inline utf8 operator +(const utf8& lhs, const utf8& rhs)
	{
		return utf8(lhs.mData + rhs.mData);
	}

	inline utf8 operator +(const utf8& lhs, utf8_view rhs)
	{
		// HACK: Avoid recursion.
		return utf8(lhs.mData + std::string(rhs.mData));
	}

	inline utf8 operator +(const utf8& lhs, const char8_t *rhs)
	{
		return utf8(lhs.mData + reinterpret_cast<const char*>(rhs));
	}

	inline utf8 operator +(const utf8& lhs, const char *rhs)
	{
		return utf8(lhs.mData + rhs);
	}

	inline utf8 operator +(const utf8& lhs, char8_t rhs)
	{
		return utf8(lhs.mData + char(rhs));
	}

	inline utf8 operator +(const utf8& lhs, char rhs)
	{
		return utf8(lhs.mData + rhs);
	}

	inline utf8 operator +(utf8_view lhs, const utf8& rhs)
	{
		// HACK: Avoid recursion.
		return utf8(std::string(lhs.mData) + rhs.mData);
	}

	inline utf8 operator +(const char8_t* lhs, const utf8& rhs)
	{
		return utf8(reinterpret_cast<const char*>(lhs) + rhs.mData);
	}

	inline utf8 operator +(const char* lhs, const utf8& rhs)
	{
		return utf8(lhs + rhs.mData);
	}

	inline utf8 operator +(char8_t lhs, const utf8& rhs)
	{
		return utf8(char(lhs) + rhs.mData);
	}

	inline utf8 operator +(char lhs, const utf8& rhs)
	{
		return utf8(lhs + rhs.mData);
	}

	inline utf8& utf8::operator +=(utf8_view rhs)
	{
		mData += rhs.mData;
		return *this;
	}

	inline utf16 operator +(const utf16 &lhs, const utf16 &rhs)
	{
		return utf16(lhs.mData + rhs.mData);
	}

	inline utf16 operator +(const utf16 &lhs, const char16_t *rhs)
	{
		return utf16(lhs.mData + rhs);
	}

	inline utf16 operator +(const utf16 &lhs, char16_t rhs)
	{
		return utf16(lhs.mData + rhs);
	}

	inline utf16 operator +(const char16_t *lhs, const utf16 &rhs)
	{
		return utf16(lhs + rhs.mData);
	}

	inline utf16 operator +(char16_t lhs, const utf16 &rhs)
	{
		return utf16(lhs + rhs.mData);
	}

	inline utf16 &operator +=(utf16 &lhs, const utf16 &rhs)
	{
		lhs.mData += rhs.mData;
		return lhs;
	}

	inline utf16 &operator +=(utf16 &lhs, const char16_t *rhs)
	{
		lhs.mData += rhs;
		return lhs;
	}

	inline utf32 operator +(const utf32 &lhs, const utf32 &rhs)
	{
		return utf32(lhs.mData + rhs.mData);
	}

	inline utf32 operator +(const utf32 &lhs, const char32_t *rhs)
	{
		return utf32(lhs.mData + rhs);
	}

	inline utf32 operator +(const utf32 &lhs, char32_t rhs)
	{
		return utf32(lhs.mData + rhs);
	}

	inline utf32 operator +(const char32_t *lhs, const utf32 &rhs)
	{
		return utf32(lhs + rhs.mData);
	}

	inline utf32 operator +(char32_t lhs, const utf32 &rhs)
	{
		return utf32(lhs + rhs.mData);
	}

	inline utf32 &operator +=(utf32 &lhs, const utf32 &rhs)
	{
		lhs.mData += rhs.mData;
		return lhs;
	}

	inline utf32 &operator +=(utf32 &lhs, const char32_t *rhs)
	{
		lhs.mData += rhs;
		return lhs;
	}

	inline utf8::utf8(utf8_view other) :
		text_base(other)
	{
	}

	inline utf16::utf16(const utf16_view &other) :
		text_base(other)
	{
	}

	inline utf32::utf32(const utf32_view &other) :
		text_base(other)
	{
	}

	inline utf8::operator utf8_view() const
	{
		return utf8_view(mData);
	}

	inline utf16::operator utf16_view() const
	{
		return utf16_view(mData);
	}

	inline utf32::operator utf32_view() const
	{
		return utf32_view(mData);
	}

	inline utf8::utf8(const std::string& data) :
		text_base(data)
	{
	}

	inline utf8::utf8(std::string&& data) :
		text_base(std::move(data))
	{
	}

	inline utf8::utf8(const utf16& u16) :
		text_base(boost::locale::conv::utf_to_utf<char, char16_t>(u16.mData.data()))
	{
	}

	inline utf8::utf8(const utf32 &u32) :
		text_base(boost::locale::conv::utf_to_utf<char, char32_t>(u32.mData.data()))
	{
	}

	inline utf8::utf8(std::initializer_list<char8_t> l) :
		text_base(l.begin(), l.end())
	{
		static_assert(sizeof(char) == sizeof(char8_t));
	}

	inline utf8::utf8(std::initializer_list<char> l) :
		text_base(l)
	{
	}

	inline utf8::utf8(const char8_t* s, size_t count) :
		text_base(reinterpret_cast<const char*>(s), count)
	{
	}

	inline utf8::utf8(const char* s, size_t count) :
		text_base(s, count)
	{
	}

	inline utf8::utf8(const char8_t* s) :
		text_base(reinterpret_cast<const char*>(s))
	{
	}

	inline utf8::utf8(const char* s) :
		text_base(s)
	{
	}

	inline utf8::utf8(const utf8::text_iterator& begin, const utf8::text_iterator& end) :
		utf8(begin.mStr->data() + begin.mCodeUnitIndex, end.mStr->data() + end.mCodeUnitIndex)
	{
	}

	template <size_t N>
	inline utf8::utf8(const char8_t (&data)[N]) :
		text_base(std::begin(data), std::end(data))
	{
	}

	template <size_t N>
	inline utf8::utf8(const char (&data)[N]) :
		text_base(data)
	{
	}

	template <typename Itr>
	inline utf8::utf8(Itr first, Itr last) :
		text_base(std::forward<Itr>(first), std::forward<Itr>(last))
	{
	}

	inline utf8::text_iterator utf8::begin() const
	{
		return text_iterator(&mData, 0);
	}

	inline utf8::text_iterator utf8::end() const
	{
		return text_iterator(&mData, mData.size());
	}

	inline utf16::utf16(const std::u16string_view &data) :
		text_base(data)
	{
	}

	inline utf16::utf16(const std::u16string &data) :
		text_base(data)
	{
	}

	inline utf16::utf16(std::u16string &&data) :
		text_base(std::move(data))
	{
	}

	inline utf16::utf16(const utf8 &u8)  :
		text_base(boost::locale::conv::utf_to_utf<char16_t, char>(u8.mData.data()))
	{
	}

	inline utf16::utf16(std::initializer_list<char16_t> l) :
		text_base(l)
	{
	}

	inline utf16::utf16(const char16_t *s, size_t count) :
		text_base(s, count)
	{
	}

	inline utf16::utf16(const char16_t *s) :
		text_base(s)
	{
	}

	inline utf16::utf16(const utf16::text_iterator &begin, const utf16::text_iterator &end) :
		utf16(begin.mStr->data() + begin.mCodeUnitIndex, end.mStr->data() + end.mCodeUnitIndex)
	{
	}

	inline utf16::utf16(utf16::text_iterator &&begin, utf16::text_iterator &&end) :
		utf16(begin.mStr->data() + begin.mCodeUnitIndex, end.mStr->data() + end.mCodeUnitIndex)
	{
	}

	inline utf16::text_iterator utf16::begin() const
	{
		return text_iterator(&mData, 0);
	}

	inline utf16::text_iterator utf16::end() const
	{
		return text_iterator(&mData, mData.size());
	}

	inline utf32::utf32(const std::u32string_view &data) :
		text_base(data)
	{
	}

	inline utf32::utf32(const std::u32string &data) :
		text_base(data)
	{
	}

	inline utf32::utf32(std::u32string &&data) :
		text_base(std::move(data))
	{
	}

	inline utf32::utf32(const utf8 &u8)  :
		text_base(boost::locale::conv::utf_to_utf<char32_t, char>(u8.mData.data()))
	{
	}

	inline utf32::utf32(std::initializer_list<char32_t> l) :
		text_base(l)
	{
	}

	inline utf32::utf32(const char32_t *s, size_t count) :
		text_base(s, count)
	{
	}

	inline utf32::utf32(const char32_t *s) :
		text_base(s)
	{
	}

	inline utf32::utf32(const utf32::text_iterator &begin, const utf32::text_iterator &end) :
		utf32(begin.mStr->data() + begin.mCodeUnitIndex, end.mStr->data() + end.mCodeUnitIndex)
	{
	}

	inline utf32::utf32(utf32::text_iterator &&begin, utf32::text_iterator &&end) :
		utf32(begin.mStr->data() + begin.mCodeUnitIndex, end.mStr->data() + end.mCodeUnitIndex)
	{
	}

	inline utf32::text_iterator utf32::begin() const
	{
		return text_iterator(&mData, 0);
	}

	inline utf32::text_iterator utf32::end() const
	{
		return text_iterator(&mData, mData.size());
	}
}

namespace std
{
	template<>
	struct hash<Kros::Utils::Text::utf8>
	{
		std::size_t operator()(const Kros::Utils::Text::utf8 &obj) const
		{
			return obj.hash_code();
		}
	};

	template<>
	struct hash<Kros::Utils::Text::utf8::text_iterator>
	{
		std::size_t operator()(const Kros::Utils::Text::utf8::text_iterator &obj) const
		{
			return obj.hash_code();
		}
	};

	template<>
	struct hash<Kros::Utils::Text::utf16>
	{
		std::size_t operator()(const Kros::Utils::Text::utf16 &obj) const
		{
			return obj.hash_code();
		}
	};

	template<>
	struct hash<Kros::Utils::Text::utf16::text_iterator>
	{
		std::size_t operator()(const Kros::Utils::Text::utf16::text_iterator &obj) const
		{
			return obj.hash_code();
		}
	};

	template<>
	struct hash<Kros::Utils::Text::utf32>
	{
		std::size_t operator()(const Kros::Utils::Text::utf32 &obj) const
		{
			return obj.hash_code();
		}
	};

	template<>
	struct hash<Kros::Utils::Text::utf32::text_iterator>
	{
		std::size_t operator()(const Kros::Utils::Text::utf32::text_iterator &obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
