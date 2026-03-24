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

#ifndef Kros_Utils_Memory_unique_array_hpp
#define Kros_Utils_Memory_unique_array_hpp

#include <memory>

namespace Kros::Utils
{
	/*!
		\brief Similar to unique_ptr<T[]>, but it keeps track of the array size.

		\tparam T The element type.
	*/
	template <typename T>
	class unique_array
	{
		public:
			using pointer = typename std::unique_ptr<T[]>::pointer;

			constexpr unique_array();
			constexpr unique_array(std::nullptr_t ptr);
			constexpr unique_array(unique_array<T> &&other);

			/*!
				\brief Construct or implicitly cast from a unique_ptr to an array of known size.
			*/
			template <size_t Size>
			constexpr unique_array(std::unique_ptr<T[Size]> &&ptr);

			/*!
				\brief Construct or implicitly cast from a pointer to an array of known size.
			*/
			template <size_t Size>
			explicit unique_array(T (*ptr)[Size]);

			unique_array &operator=(unique_array &&rhs);
			unique_array &operator=(std::nullptr_t rhs);

			operator bool() const;
			T &operator[](size_t index) const;

			pointer release();

			T *data() const;
			size_t size() const;
		private:
			std::unique_ptr<T[]> mPtr;
			size_t mSize;
	};

	template <typename T>
	inline constexpr unique_array<T>::unique_array() :
		mPtr(nullptr),
		mSize(0)
	{
	}

	template <typename T>
	inline constexpr unique_array<T>::unique_array(std::nullptr_t ptr) :
		mPtr(ptr),
		mSize(0)
	{
	}

	template <typename T>
	inline constexpr unique_array<T>::unique_array(unique_array<T> &&other) :
		mPtr(std::move(other.mPtr)),
		mSize(std::exchange(other.mSize, 0))
	{
	}

	template <typename T>
	template <size_t Size>
	inline constexpr unique_array<T>::unique_array(std::unique_ptr<T[Size]> &&ptr) :
		mPtr(std::move(ptr)),
		mSize(Size)
	{
	}

	template <typename T>
	template <size_t Size>
	inline unique_array<T>::unique_array(T (*ptr)[Size]) :
		mPtr(ptr),
		mSize(Size)
	{
	}

	template <typename T>
	inline unique_array<T> &unique_array<T>::operator =(unique_array<T> &&rhs)
	{
		mPtr = std::move(rhs.mPtr);
		mSize = std::exchange(rhs.mSize, 0);

		return *this;
	}

	template <typename T>
	inline unique_array<T> &unique_array<T>::operator =(std::nullptr_t rhs)
	{
		mPtr = rhs;
		mSize = 0;

		return *this;
	}

	template <typename T>
	inline unique_array<T>::operator bool() const
	{
		return mPtr;
	}

	template <typename T>
	T &unique_array<T>::operator[](size_t index) const
	{
		return mPtr[index];
	}

	template <typename T>
	typename unique_array<T>::pointer unique_array<T>::release()
	{
		pointer ptr = mPtr.release();
		mSize = 0;
		return ptr;
	}

	template <typename T>
	T *unique_array<T>::data() const
	{
		return mPtr.get();
	}

	template <typename T>
	size_t unique_array<T>::size() const
	{
		return mSize;
	}
}

#endif
