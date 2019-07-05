#ifndef Unicorn_Utils_array_proxy_hpp
#define Unicorn_Utils_array_proxy_hpp

#include <cstddef>
#include <stdexcept>

namespace Unicorn::Utils
{
	template <typename T>
	class array_view;

	template <typename T>
	class array_proxy
	{
		public:
			constexpr array_proxy(T *data, size_t size);
			constexpr array_proxy(T (&data)[], size_t size);

			template <size_t L>
			constexpr array_proxy(T (&data)[L]);

			template <typename U>
			constexpr array_proxy(const array_proxy<U> &obj);

			constexpr operator array_view<T>() const;

			constexpr T &at(size_t index) const;
			constexpr T &operator[](size_t index) const;
			constexpr T &front() const;
			constexpr T &back() const;
			constexpr T *data() const;

			// TODO: Finish
			constexpr T *begin() const;
			constexpr T *end() const;
			constexpr T *cbegin() const;
			constexpr T *cend() const;
			constexpr size_t size() const;
		private:
			T *mData;
			const size_t mSize;
	};
}

#include "array_view.hpp"

namespace Unicorn::Utils
{
	template <typename T>
	constexpr array_proxy<T>::array_proxy(T *data, size_t size) :
		mData(data),
		mSize(size)
	{
	}

	template <typename T>
	constexpr array_proxy<T>::array_proxy(T (&data)[], size_t size) :
		mData(&data[0]),
		mSize(size)
	{
	}

	template <typename T>
	template <size_t L>
	constexpr array_proxy<T>::array_proxy(T (&data)[L]) :
		mData(&data[0]),
		mSize(L)
	{
	}

	template <typename T>
	template <typename U>
	constexpr array_proxy<T>::array_proxy(const array_proxy<U> &obj) :
		mData(obj.mData),
		mSize(obj.mSize)
	{
	}

	template <typename T>
	constexpr array_proxy<T>::operator array_view<T>() const
	{
		return array_view<T>(mData, mSize);
	}

	template <typename T>
	constexpr T &array_proxy<T>::at(size_t index) const
	{
		if (0 <= index and index < mSize)
			return mData[index];
		else
			throw std::out_of_range("Unicorn::Utils::array_proxy index out of range");
	}

	template <typename T>
	constexpr T &array_proxy<T>::operator[](size_t index) const
	{
		return mData[index];
	}

	template <typename T>
	constexpr T &array_proxy<T>::front() const
	{
		return mData[0];
	}

	template <typename T>
	constexpr T &array_proxy<T>::back() const
	{
		return mData[mSize - 1];
	}

	template <typename T>
	constexpr T *array_proxy<T>::data() const
	{
		return mData;
	}

	template <typename T>
	constexpr T *array_proxy<T>::begin() const
	{
		return mData;
	}

	template <typename T>
	constexpr T *array_proxy<T>::end() const
	{
		return mData + mSize;
	}

	template <typename T>
	constexpr T *array_proxy<T>::cbegin() const
	{
		return begin();
	}

	template <typename T>
	constexpr T *array_proxy<T>::cend() const
	{
		return end();
	}

	template <typename T>
	constexpr size_t array_proxy<T>::size() const
	{
		return mSize;
	}
}

#endif
