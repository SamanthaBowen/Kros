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

#ifndef Kros_Utils_Text_utf_view_hpp
#define Kros_Utils_Text_utf_view_hpp

// TODO: Move all text stuff from Utils::Text to just Utils.

#include "segment_type.hpp"
#include "detail/text_base_view.hpp"

namespace Kros::Utils::Text
{
	class utf8_view;
	class utf16_view;
	class utf32_view;

	class utf8;

	utf8 operator +(const utf8 &lhs, utf8_view rhs);

	/*!
		\ingroup Kros_Cpp_Utils
		\brief Similar to std::u8string_view and std::string_view, but explicitly views UTF-8 text.

		Unlike std::u8string_view, this has advanced text iterations features.
	*/
	class utf8_view :
		public detail::text_base_view<char>
	{
		friend utf8;
		friend utf8 operator +(const utf8 &lhs, utf8_view rhs);
		friend utf8 operator +(utf8_view lhs, const utf8& rhs);

		public:
			class text_iterator
			{
				friend class utf8_view;

				public:
					operator const char*() const;

					constexpr bool operator ==(const text_iterator& rhs) const;
					constexpr bool operator !=(const text_iterator& rhs) const;
					constexpr bool operator <(const text_iterator& rhs) const;
					constexpr bool operator <=(const text_iterator& rhs) const;

					size_t hash_code() const;

					char32_t get_codepoint() const;		//!< The current codepoint at this text iterator.
					utf8_view get_character() const;	//!< The current character at this text iterator.
					utf8_view get_line() const;			//!< The current line of text at this text iterator.

					//! \brief Offset this iterator by the given segment type and segment count.
					text_iterator &offset(segment_type type, ssize_t amount);

					//! \brief Align this iterator to the begining of the current segment of the given type.
					text_iterator &align(segment_type type);

					size_t get_codeunit_index() const;		//!< The codeunit index of this text iterator.
					size_t get_codepoint_index() const;		//!< The codepoint index of this text iterator.
					size_t get_character_index() const;		//!< The character index of this text iterator.
					size_t get_line_index() const;			//!< The line index of this text iterator.
					size_t get_linechar_index() const;		//!< The character index within the current line of this text iterator.
				private:
					std::string_view mStr;
					std::string::size_type mCodeUnitIndex;

					constexpr text_iterator(std::string_view str, std::string::size_type codeUnitIndex);
			};

			constexpr utf8_view() = default;
			constexpr utf8_view(const utf8_view& obj) = default;
			utf8_view(std::u8string_view other);
			constexpr utf8_view(std::string_view other);
			constexpr utf8_view(const std::string& other);

			//! \brief Construct or implicit cast from null-terminated UTF-8 string literal.
			template <size_t N>
			utf8_view(const char8_t (&data)[N]);

			//! \brief Construct or implicit cast from null-terminated UTF-8 string literal.
			template <size_t N>
			constexpr utf8_view(const char (&data)[N]);

			explicit utf8_view(const char8_t* data);
			utf8_view(const char8_t* data, size_type count);
			constexpr explicit utf8_view(const char* data);
			constexpr utf8_view(const char* data, size_type count);

			inline bool operator ==(utf8_view rhs) const
			{
				return mData == rhs.mData;
			}

			inline bool operator !=(utf8_view rhs) const
			{
				return mData != rhs.mData;
			}

			size_t length(segment_type segmentType) const;	//!< Get the number of segments of the given segment type.
			constexpr text_iterator begin() const;
			constexpr text_iterator end() const;
	};

	//! \brief Similar to std::u16string_view, but explicitly views UTF-16 text.
	class utf16_view :
		public detail::text_base_view<char16_t>
	{
		public:
			// TODO: text_iterator

			constexpr utf16_view() = default;
			constexpr utf16_view(const utf16_view &obj) = default;
			constexpr utf16_view(const std::u16string_view &other);

			template <size_t N>
			constexpr utf16_view(const char16_t (&data)[N]);

			constexpr explicit utf16_view(const char16_t *data);
			constexpr utf16_view(const char16_t *data, size_type count);
	};

	//! \brief Similar to std::u32string_view, but explicitly views UTF-32 text.
	class utf32_view :
		public detail::text_base_view<char32_t>
	{
		public:
			// TODO: text_iterator

			constexpr utf32_view() = default;
			constexpr utf32_view(const utf32_view &obj) = default;
			constexpr utf32_view(const std::u32string_view &other);

			template <size_t N>
			constexpr utf32_view(const char32_t (&data)[N]);

			constexpr explicit utf32_view(const char32_t *data);
			constexpr utf32_view(const char32_t *data, size_type count);
	};

	inline constexpr utf8_view::text_iterator::text_iterator(std::string_view str, std::string::size_type codeUnitIndex) :
		mStr(str),
		mCodeUnitIndex(codeUnitIndex)
	{
	}

	inline utf8_view::text_iterator::operator const char*() const
	{
		return mStr.data() + mCodeUnitIndex;
	}

	inline constexpr bool utf8_view::text_iterator::operator ==(const text_iterator &rhs) const
	{
		return
			mStr.data() == rhs.mStr.data() and
			mStr.size() == rhs.mStr.size() and
			mCodeUnitIndex == rhs.mCodeUnitIndex;
	}

	inline constexpr bool utf8_view::text_iterator::operator !=(const text_iterator &rhs) const
	{
		return
			mStr.data() != rhs.mStr.data() or
			mStr.size() != rhs.mStr.size() or
			mCodeUnitIndex != rhs.mCodeUnitIndex;
	}

	inline constexpr bool utf8_view::text_iterator::operator <(const text_iterator &rhs) const
	{
		return
			mStr.data() == rhs.mStr.data() and
			mStr.size() == rhs.mStr.size() and
			mCodeUnitIndex < rhs.mCodeUnitIndex;
	}

	inline constexpr bool utf8_view::text_iterator::operator <=(const text_iterator &rhs) const
	{
		return
			mStr.data() == rhs.mStr.data() and
			mStr.size() == rhs.mStr.size() and
			mCodeUnitIndex <= rhs.mCodeUnitIndex;
	}

	inline utf8_view::utf8_view(std::u8string_view other) :
		detail::text_base_view<char>(reinterpret_cast<const char*>(other.data()), other.size())
	{
	}

	inline constexpr utf8_view::utf8_view(std::string_view other) :
		detail::text_base_view<char>(other)
	{
	}

	inline constexpr utf8_view::utf8_view(const std::string& other) :
		detail::text_base_view<char>(std::string_view(other))
	{
	}

	template <size_t N>
	inline utf8_view::utf8_view(const char8_t (&data)[N]) :
		detail::text_base_view<char>(reinterpret_cast<const char(&)[N]>(data))
	{
	}

	template <size_t N>
	inline constexpr utf8_view::utf8_view(const char (&data)[N]) :
		detail::text_base_view<char>(data)
	{
	}

	inline utf8_view::utf8_view(const char8_t *data) :
		detail::text_base_view<char>(reinterpret_cast<const char*>(data))
	{
	}

	inline constexpr utf8_view::utf8_view(const char *data) :
		detail::text_base_view<char>(data)
	{
	}

	inline utf8_view::utf8_view(const char8_t *data, size_type count) :
		detail::text_base_view<char>(reinterpret_cast<const char*>(data), count)
	{
	}

	inline constexpr utf8_view::utf8_view(const char *data, size_type count) :
		detail::text_base_view<char>(data, count)
	{
	}

	inline constexpr utf16_view::utf16_view(const std::u16string_view &other) :
		detail::text_base_view<char16_t>(other)
	{
	}

	template <size_t N>
	inline constexpr utf16_view::utf16_view(const char16_t (&data)[N]) :
		detail::text_base_view<char16_t>(data)
	{
	}

	inline constexpr utf16_view::utf16_view(const char16_t *data) :
		detail::text_base_view<char16_t>(data)
	{
	}

	inline constexpr utf16_view::utf16_view(const char16_t *data, size_type count) :
		detail::text_base_view<char16_t>(data, count)
	{
	}

	inline constexpr utf32_view::utf32_view(const std::u32string_view &other) :
		detail::text_base_view<char32_t>(other)
	{
	}

	template <size_t N>
	inline constexpr utf32_view::utf32_view(const char32_t (&data)[N]) :
		detail::text_base_view<char32_t>(data)
	{
	}

	inline constexpr utf32_view::utf32_view(const char32_t *data) :
		detail::text_base_view<char32_t>(data)
	{
	}

	inline constexpr utf32_view::utf32_view(const char32_t *data, size_type count) :
		detail::text_base_view<char32_t>(data, count)
	{
	}

	inline constexpr utf8_view::text_iterator utf8_view::begin() const
	{
		return text_iterator(mData, 0);
	}

	inline constexpr utf8_view::text_iterator utf8_view::end() const
	{
		return text_iterator(mData, mData.size());
	}
}

namespace std
{
	template<>
	struct hash<Kros::Utils::Text::utf8_view::text_iterator>
	{
		std::size_t operator()(const Kros::Utils::Text::utf8_view::text_iterator &obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
