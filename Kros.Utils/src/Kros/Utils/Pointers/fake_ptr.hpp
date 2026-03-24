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

#ifndef Kros_Utils_Pointers_fake_ptr_hpp
#define Kros_Utils_Pointers_fake_ptr_hpp

#include <memory>

namespace Kros::Utils
{
	/*!
		\ingroup Kros_Cpp_Utils
		\brief A wrapper for a value that is accessed like a pointer.

		\param T The element type.
	*/
	template <typename T>
	class fake_ptr
	{
		public:
			using value_type = T;

			fake_ptr(const fake_ptr<T> &other);
			fake_ptr(fake_ptr<T> &&other);

			explicit fake_ptr(const T &value);
			explicit fake_ptr(T &&value);

			/*!
				\brief Whether this pointer-like structure is valid, which is always true.

				\returns true
			*/
			explicit operator bool() const noexcept;

			fake_ptr &operator =(const fake_ptr<T> &rhs);
			fake_ptr &operator =(fake_ptr<T> &&rhs);

			bool operator==(const fake_ptr<T> &rhs) const;
			bool operator!=(const fake_ptr<T> &rhs) const;

			const T &operator *() const&;
			T &operator *() &;
			T &&operator *() &&;
			const T *operator ->() const;
			T *operator ->();
		private:
			T mValue;
	};

	template <typename T>
	inline fake_ptr<T>::fake_ptr(const fake_ptr<T> &other) :
		mValue(other.mValue)
	{
	}

	template <typename T>
	inline fake_ptr<T>::fake_ptr(fake_ptr<T> &&other) :
		mValue(std::move(other.mValue))
	{
	}

	template <typename T>
	inline fake_ptr<T>::fake_ptr(const T &other) :
		mValue(other)
	{
	}

	template <typename T>
	inline fake_ptr<T>::fake_ptr(T &&other) :
		mValue(std::move(other))
	{
	}

	template <typename T>
	inline fake_ptr<T>::operator bool() const noexcept
	{
		return true;
	}

	template <typename T>
	inline fake_ptr<T> &fake_ptr<T>::operator =(const fake_ptr<T> &rhs)
	{
		mValue = rhs.mValue;
		return *this;
	}

	template <typename T>
	inline fake_ptr<T> &fake_ptr<T>::operator =(fake_ptr<T> &&rhs)
	{
		mValue = std::move(rhs.mValue);
		return *this;
	}

	template <typename T>
	inline bool fake_ptr<T>::operator ==(const fake_ptr &rhs) const
	{
		return mValue == rhs.mValue;
	}

	template <typename T>
	inline bool fake_ptr<T>::operator !=(const fake_ptr &rhs) const
	{
		return mValue != rhs.mValue;
	}

	template <typename T>
	inline const T &fake_ptr<T>::operator *() const&
	{
		return mValue;
	}

	template <typename T>
	inline T &fake_ptr<T>::operator *() &
	{
		return mValue;
	}

	template <typename T>
	inline T &&fake_ptr<T>::operator *() &&
	{
		return std::move(mValue);
	}

	template <typename T>
	inline const T *fake_ptr<T>::operator ->() const
	{
		return &mValue;
	}

	template <typename T>
	inline T *fake_ptr<T>::operator ->()
	{
		return &mValue;
	}
}

#endif
