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

#ifndef Kros_Utils_Text_detail_text_base_hpp
#define Kros_Utils_Text_detail_text_base_hpp

#include <iostream>
#include <utility>

namespace Kros::Utils::Text::detail
{
	/*!
		\brief A base class of text types with an explicitly specified encoding scheme.

		\param String The underlying string type.
	*/
	template <typename Char>
	class text_base
	{
		protected:
			std::basic_string<Char> mData;
		public:
			using size_type = typename std::basic_string<Char>::size_type;
			using value_type = typename std::basic_string<Char>::value_type;

			template <typename Stream>
			friend auto operator<<(Stream &stream, const text_base<Char> &text) -> decltype(stream << std::declval<std::basic_string<Char>>())
			{
				return stream << text.mData;
			}

			text_base();
			text_base(const text_base &obj);
			text_base(text_base &&obj);

			template <size_t N>
			text_base(const value_type (&data)[N]);

			text_base(std::initializer_list<value_type> l);

			template <typename Itr>
			text_base(Itr first, Itr last);

			text_base(const std::basic_string_view<Char> &data) :
				mData(data)
			{
			}

			text_base(const std::basic_string<Char> &data) :
				mData(data)
			{
			}

			text_base(std::basic_string<Char> &&data) :
				mData(std::move(data))
			{
			}

			text_base(const value_type *s, size_type count) :
				mData(s, count)
			{
			}

			text_base(const value_type *s) :
				mData(s)
			{
			}

			operator const std::basic_string_view<Char>() const
			{
				return mData;
			}

			operator const std::basic_string<Char> &() const
			{
				return mData;
			}

			operator std::basic_string<Char> &()
			{
				return mData;
			}

			bool operator ==(const text_base<Char> &rhs) const
			{
				return mData == rhs.mData;
			}

			bool operator !=(const text_base<Char> &rhs) const
			{
				return mData != rhs.mData;
			}

			bool operator <(const text_base<Char> &rhs) const
			{
				return mData < rhs.mData;
			}

			bool operator >(const text_base<Char> &rhs) const
			{
				return mData > rhs.mData;
			}

			bool operator <=(const text_base<Char> &rhs) const
			{
				return mData <= rhs.mData;
			}

			bool operator >=(const text_base<Char> &rhs) const
			{
				return mData >= rhs.mData;
			}

			text_base &operator =(const text_base &rhs) = default;
			text_base &operator =(text_base &&rhs) = default;

			const Char &operator[](size_type index) const;

			size_t hash_code() const
			{
				return std::hash<std::basic_string<Char>>()(mData);
			}

			void push_back(value_type c)
			{
				mData.push_back(c);
			}

			void reserve(size_t newCapacity)
			{
				mData.reserve(newCapacity);
			}

			decltype(auto) data() const
			{
				return mData.data();
			}

			decltype(auto) c_str() const
			{
				return mData.c_str();
			}

			template <typename T>
			inline constexpr size_type find(T&& x, size_type pos = 0) const
			{
				return mData.find(std::forward<T>(x), pos);
			}
	};

	template <typename Char>
	inline text_base<Char>::text_base()
	{
	}

	template <typename Char>
	inline text_base<Char>::text_base(const text_base &obj) :
		mData(obj.mData)
	{
	}

	template <typename Char>
	inline text_base<Char>::text_base(text_base &&obj) :
		mData(std::move(obj.mData))
	{
	}

	template <typename Char>
	template <size_t N>
	inline text_base<Char>::text_base(const value_type (&data)[N]) :
		mData(data, N - 1)
	{
	}

	template <typename Char>
	inline text_base<Char>::text_base(std::initializer_list<value_type> l) :
		mData(l)
	{
	}

	template <typename Char>
	template <typename Itr>
	inline text_base<Char>::text_base(Itr first, Itr last) :
		mData(first, last)
	{
	}

	template <typename Char>
	inline const Char &text_base<Char>::operator[](size_type index) const
	{
		return mData[index];
	}
}

#endif
