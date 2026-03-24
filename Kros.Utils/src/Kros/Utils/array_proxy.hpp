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

#ifndef Kros_Utils_array_proxy_hpp
#define Kros_Utils_array_proxy_hpp

#include <array>
#include <vector>
#include <cstddef>
#include <stdexcept>

namespace Kros::Utils
{
	/*!
		\brief A reference to contiguous placed elements.

		\tparam T The element type.
	*/
	template <typename T>
	class array_proxy;

	/*!
		\brief A read-only view of contiguous placed elements.

		\tparam T The element type.
	*/
	template <typename T>
	using array_view = array_proxy<const T>;

	namespace detail
	{
		template <typename T>
		class array_proxy_impl
		{
			template <typename U>
			friend class Utils::array_proxy;

			public:
				constexpr T &at(size_t index) const;
				constexpr T &operator[](size_t index) const;
				constexpr T &front() const;
				constexpr T &back() const;
				constexpr T *data() const;

				constexpr T *begin() const;
				constexpr T *end() const;
				constexpr const T *cbegin() const;
				constexpr const T *cend() const;

				constexpr std::reverse_iterator<T *> rbegin() const;
				constexpr std::reverse_iterator<T *> rend() const;
				constexpr std::reverse_iterator<const T *> crbegin() const;
				constexpr std::reverse_iterator<const T *> crend() const;

				constexpr bool empty() const;
				constexpr size_t size() const;
			private:
				T *mData;
				size_t mSize;

				constexpr array_proxy_impl(T *data, size_t size);
		};
	}

	template <typename T>
	class array_proxy :
		public detail::array_proxy_impl<T>
	{
		public:
			constexpr array_proxy(T *data, size_t size);
			constexpr array_proxy(T (&data)[], size_t size);

			template <size_t L>
			constexpr array_proxy(T (&data)[L]);

			template <size_t L>
			constexpr array_proxy(std::array<T, L>& data);

			constexpr array_proxy(std::vector<T>& data);

			template <typename U>
			constexpr array_proxy(array_proxy<U> obj);

			constexpr operator array_view<T>() const;

			constexpr array_proxy<T> subspan(size_t offset) const;
			constexpr array_proxy<T> subspan(size_t offset, size_t size) const;

			// TODO: fill
	};

	template <typename T>
	class array_proxy<const T> :
		public detail::array_proxy_impl<const T>
	{
		public:
			constexpr array_proxy(const T *data, size_t size);
			constexpr array_proxy(const T (&data)[], size_t size);
			
			template <size_t L>
			constexpr array_proxy(const T (&data)[L]);

			template <size_t L>
			constexpr array_proxy(const std::array<T, L>& data);

			constexpr array_proxy(const std::vector<T>& data);

			template <typename U>
			constexpr array_proxy(array_proxy<U> obj);

			// TODO: vector

			constexpr array_proxy<const T> subspan(size_t offset) const;
			constexpr array_proxy<const T> subspan(size_t offset, size_t size) const;
	};

	template <typename T>
	inline constexpr detail::array_proxy_impl<T>::array_proxy_impl(T *data, size_t size) :
		mData(data),
		mSize(size)
	{
	}

	template <typename T>
	inline constexpr T &detail::array_proxy_impl<T>::at(size_t index) const
	{
		if (0 <= index and index < mSize)
			return mData[index];
		else
			throw std::out_of_range("Kros::Utils::array_proxy index out of range");
	}

	template <typename T>
	inline constexpr T &detail::array_proxy_impl<T>::operator[](size_t index) const
	{
		return mData[index];
	}

	template <typename T>
	inline constexpr T &detail::array_proxy_impl<T>::front() const
	{
		return mData[0];
	}

	template <typename T>
	inline constexpr T &detail::array_proxy_impl<T>::back() const
	{
		return mData[mSize - 1];
	}

	template <typename T>
	inline constexpr T *detail::array_proxy_impl<T>::data() const
	{
		return mData;
	}

	template <typename T>
	inline constexpr T *detail::array_proxy_impl<T>::begin() const
	{
		return mData;
	}

	template <typename T>
	inline constexpr T *detail::array_proxy_impl<T>::end() const
	{
		return mData + mSize;
	}

	template <typename T>
	inline constexpr const T *detail::array_proxy_impl<T>::cbegin() const
	{
		return begin();
	}

	template <typename T>
	inline constexpr const T *detail::array_proxy_impl<T>::cend() const
	{
		return end();
	}

	template <typename T>
	inline constexpr std::reverse_iterator<T *> detail::array_proxy_impl<T>::rbegin() const
	{
		return std::make_reverse_iterator(end());
	}

	template <typename T>
	inline constexpr std::reverse_iterator<T *> detail::array_proxy_impl<T>::rend() const
	{
		return std::make_reverse_iterator(begin());
	}

	template <typename T>
	inline constexpr std::reverse_iterator<const T *> detail::array_proxy_impl<T>::crbegin() const
	{
		return rbegin();
	}

	template <typename T>
	inline constexpr std::reverse_iterator<const T *> detail::array_proxy_impl<T>::crend() const
	{
		return rend();
	}

	template <typename T>
	inline constexpr bool detail::array_proxy_impl<T>::empty() const
	{
		return mSize == 0;
	}

	template <typename T>
	inline constexpr size_t detail::array_proxy_impl<T>::size() const
	{
		return mSize;
	}

	template <typename T>
	inline constexpr array_proxy<T>::array_proxy(T *data, size_t size) :
		detail::array_proxy_impl<T>(data, size)
	{
	}

	template <typename T>
	inline constexpr array_proxy<const T>::array_proxy(const T *data, size_t size) :
		detail::array_proxy_impl<const T>(data, size)
	{
	}

	template <typename T>
	inline constexpr array_proxy<T>::array_proxy(T (&data)[], size_t size) :
		detail::array_proxy_impl<T>(&data[0], size)
	{
	}

	template <typename T>
	inline constexpr array_proxy<const T>::array_proxy(const T (&data)[], size_t size) :
		detail::array_proxy_impl<const T>(&data[0], size)
	{
	}

	template <typename T>
	template <size_t L>
	inline constexpr array_proxy<T>::array_proxy(T (&data)[L]) :
		detail::array_proxy_impl<T>(&data[0], L)
	{
	}

	template <typename T>
	template <size_t L>
	inline constexpr array_proxy<const T>::array_proxy(const T (&data)[L]) :
		detail::array_proxy_impl<const T>(&data[0], L)
	{
	}

	template <typename T>
	template <size_t L>
	inline constexpr array_proxy<T>::array_proxy(std::array<T, L>& data) :
		detail::array_proxy_impl<T>(data.data(), L)
	{
	}

	template <typename T>
	template <size_t L>
	inline constexpr array_proxy<const T>::array_proxy(const std::array<T, L>& data) :
		detail::array_proxy_impl<const T>(data.data(), L)
	{
	}

	template <typename T>
	inline constexpr array_proxy<T>::array_proxy(std::vector<T>& data) :
		detail::array_proxy_impl<T>(data.data(), data.size())
	{
	}

	template <typename T>
	inline constexpr array_proxy<const T>::array_proxy(const std::vector<T>& data) :
		detail::array_proxy_impl<const T>(data.data(), data.size())
	{
	}

	template <typename T>
	template <typename U>
	inline constexpr array_proxy<T>::array_proxy(array_proxy<U> obj) :
		detail::array_proxy_impl<T>(obj.data(), obj.size())
	{
		static_assert(sizeof(U) == sizeof(T));
	}

	template <typename T>
	template <typename U>
	inline constexpr array_proxy<const T>::array_proxy(array_proxy<U> obj) :
		detail::array_proxy_impl<const T>(obj.data(), obj.size())
	{
		static_assert(sizeof(U) == sizeof(T));
	}

	template <typename T>
	inline constexpr array_proxy<T>::operator array_view<T>() const
	{
		return array_view<T>(detail::array_proxy_impl<T>::data(), detail::array_proxy_impl<T>::size());
	}

	template <typename T>
	constexpr array_proxy<T> array_proxy<T>::subspan(size_t offset) const
	{
		return subspan(offset, detail::array_proxy_impl<T>::size() - offset);
	}

	template <typename T>
	constexpr array_proxy<const T> array_proxy<const T>::subspan(size_t offset) const
	{
		return subspan(offset, detail::array_proxy_impl<const T>::size() - offset);
	}

	template <typename T>
	constexpr array_proxy<T> array_proxy<T>::subspan(size_t offset, size_t count) const
	{
		return array_proxy<T>(detail::array_proxy_impl<T>::data() + offset, count);
	}

	template <typename T>
	constexpr array_proxy<const T> array_proxy<const T>::subspan(size_t offset, size_t count) const
	{
		return array_proxy<const T>(detail::array_proxy_impl<const T>::data() + offset, count);
	}
}

#endif
