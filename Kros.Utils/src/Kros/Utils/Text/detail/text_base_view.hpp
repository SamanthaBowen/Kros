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

#ifndef Kros_Utils_Text_detail_text_base_view_hpp
#define Kros_Utils_Text_detail_text_base_view_hpp

#include <iostream>
#include <utility>

namespace Kros::Utils::Text::detail
{
	// TODO: Document
	template <typename Char>
	class text_base_view
	{
		protected:
			std::basic_string_view<Char> mData;
		public:
			using size_type = typename std::basic_string_view<Char>::size_type;
			using value_type = typename std::basic_string_view<Char>::value_type;

			template <typename Stream>
			friend auto operator<<(Stream &stream, const text_base_view<Char> &text)
				-> decltype(stream << std::declval<std::basic_string_view<Char>>())
			{
				return stream << text.mData;
			}

			constexpr text_base_view() = default;
			constexpr text_base_view(const text_base_view &obj) = default;
			constexpr text_base_view(const std::basic_string_view<Char> &other);

			template <size_t N>
			constexpr text_base_view(const Char (&data)[N]);

			constexpr explicit text_base_view(const value_type *data);
			constexpr text_base_view(const value_type *data, size_type count);

			constexpr operator const std::basic_string_view<Char> &() const;
			constexpr operator std::basic_string_view<Char> &();

			bool operator ==(const text_base_view<Char> &rhs) const;
			bool operator !=(const text_base_view<Char> &rhs) const;
			bool operator <(const text_base_view<Char> &rhs) const;
			bool operator >(const text_base_view<Char> &rhs) const;
			bool operator <=(const text_base_view<Char> &rhs) const;
			bool operator >=(const text_base_view<Char> &rhs) const;

			text_base_view &operator =(const text_base_view &rhs) = default;
			text_base_view &operator =(text_base_view &&rhs) = default;

			const Char& operator[](size_t index) const;
			
			size_t hash_code() const;

			const Char* data() const;
			size_t size();
			
			// TODO: Other Functions
	};

	template <typename Char>
	inline constexpr text_base_view<Char>::text_base_view(const std::basic_string_view<Char> &other) :
		mData(other)
	{
	}

	template <typename Char>
	template <size_t N>
	inline constexpr text_base_view<Char>::text_base_view(const Char (&data)[N]) :
		mData((const Char *)(data), N - 1)
	{
	}

	template <typename Char>
	inline constexpr text_base_view<Char>::text_base_view(const value_type *data) :
		mData(data)
	{
	}

	template <typename Char>
	inline constexpr text_base_view<Char>::text_base_view(const value_type *data, size_type count) :
		mData(data, count)
	{
	}

	template <typename Char>
	inline constexpr text_base_view<Char>::operator const std::basic_string_view<Char> &() const
	{
		return mData;
	}

	template <typename Char>
	inline constexpr text_base_view<Char>::operator std::basic_string_view<Char> &()
	{
		return mData;
	}

	template <typename Char>
	inline bool text_base_view<Char>::operator ==(const text_base_view<Char> &rhs) const
	{
		return mData == rhs.mData;
	}

	template <typename Char>
	inline bool text_base_view<Char>::operator !=(const text_base_view<Char> &rhs) const
	{
		return mData != rhs.mData;
	}

	template <typename Char>
	inline bool text_base_view<Char>::operator <(const text_base_view<Char> &rhs) const
	{
		return mData < rhs.mData;
	}

	template <typename Char>
	inline bool text_base_view<Char>::operator >(const text_base_view<Char> &rhs) const
	{
		return mData > rhs.mData;
	}

	template <typename Char>
	inline bool text_base_view<Char>::operator <=(const text_base_view<Char> &rhs) const
	{
		return mData <= rhs.mData;
	}

	template <typename Char>
	inline bool text_base_view<Char>::operator >=(const text_base_view<Char> &rhs) const
	{
		return mData >= rhs.mData;
	}

	template <typename Char>
	inline const Char& text_base_view<Char>::operator[](size_t index) const
	{
		return mData[index];
	}
	
	template <typename Char>
	inline size_t text_base_view<Char>::hash_code() const
	{
		return std::hash<std::basic_string_view<Char>>()(mData);
	}

	template <typename Char>
	inline const Char* text_base_view<Char>::data() const
	{
		return mData.data();
	}
	
	template <typename Char>
	inline size_t text_base_view<Char>::size()
	{
		return mData.size();
	}
}

#endif
