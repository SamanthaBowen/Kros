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

#ifndef Kros_Utils_Pointers_value_ptr_hpp
#define Kros_Utils_Pointers_value_ptr_hpp

#include <memory>

#include "Kros/Utils/Hash/hasher.hpp"

namespace Kros::Utils
{
	template <typename T>
	class value_ptr;

	template <typename T, typename... Args>
	value_ptr<T> make_value(Args &&... args);

	/*!
		\brief A value-semantics pointer.

		The idea for this kind of pointer is not unique and alternative implementations can be found on the Web.
		This is also similar to `poly_any`, but this does not support polymorphic types and does not require that the element type implement `clonable`.

		\tparam T The element type.
	*/
	template <typename T>
	class value_ptr
	{
		template <typename U, typename... Args>
		friend value_ptr<U> Utils::make_value(Args &&... args);

		public:
			//! \brief Construct an empty value_ptr.
			value_ptr();

			//! \brief Construct an empty value_ptr.
			value_ptr(std::nullptr_t other);

			value_ptr(const value_ptr<T>& other);
			value_ptr(value_ptr<T>& other);
			value_ptr(value_ptr<T>&& other);

			template <typename U>
			value_ptr(U&& other);

			/*!
				\brief Gets whether this pointer is value.

				\returns If this pointer is empty.
			*/
			explicit operator bool() const noexcept;

			value_ptr &operator =(std::nullptr_t rhs);
			value_ptr &operator =(const T& rhs);
			value_ptr &operator =(T&& rhs);
			value_ptr &operator =(const value_ptr<T>& rhs);
			value_ptr &operator =(value_ptr<T>&& rhs);

			/*!
				\brief Compares this and rhs for equality.

				\returns Whether the value held by this is equal to rhs.
			*/
			bool operator==(const T& rhs) const;

			/*!
				\brief Compares this and rhs for inequality.

				\returns Whether this is empty or the value held by this is not equal to rhs.
			*/
			bool operator!=(const T& rhs) const;

			/*!
				\brief Compares the values of this and rhs for equality

				\returns Whether the values held by this and rhs are equal or both this and rhs are empty.
			*/
			bool operator==(const value_ptr<T>& rhs) const;

			/*!
				\brief Compares the values of this and rhs for inequality

				\returns Whether the values held by this and rhs are inequal.
			*/
			bool operator!=(const value_ptr<T>& rhs) const;

			const T &operator *() const&;
			T &operator *() &;
			T &&operator *() &&;
			const T *operator ->() const;
			T *operator ->();

			//! \brief Get the hash code of the value.
			size_t hash_code() const;
		private:
			std::unique_ptr<T> mPtr;

			value_ptr(std::unique_ptr<T>&& other);
	};

	template <typename T>
	value_ptr(T) -> value_ptr<T>;

	template <typename T>
	inline value_ptr<T>::value_ptr()
	{
	}

	template <typename T>
	inline value_ptr<T>::value_ptr(std::nullptr_t other) :
		mPtr(other)
	{
	}

	template <typename T>
	inline value_ptr<T>::value_ptr(const value_ptr<T>& other) :
		mPtr(other ? std::make_unique<T>(*other) : std::unique_ptr<T>(nullptr))
	{
	}

	template <typename T>
	inline value_ptr<T>::value_ptr(value_ptr<T>& other) :
		mPtr(other ? std::make_unique<T>(*other) : std::unique_ptr<T>(nullptr))
	{
	}

	template <typename T>
	inline value_ptr<T>::value_ptr(value_ptr<T>&& other) :
		mPtr(std::move(other.mPtr))
	{
	}

	template <typename T>
	template <typename U>
	inline value_ptr<T>::value_ptr(U&& other) :
		mPtr(std::make_unique<T>(std::forward<U>(other)))
	{
	}

	template <typename T>
	inline value_ptr<T>::value_ptr(std::unique_ptr<T>&& other) :
		mPtr(std::move(other))
	{
	}

	template <typename T, typename... Args>
	inline value_ptr<T> make_value(Args&&... args)
	{
		return value_ptr<T>(std::make_unique<T>(std::forward<Args>(args)...));
	}

	template <typename T>
	inline value_ptr<T>::operator bool() const noexcept
	{
		return bool(mPtr);
	}

	template <typename T>
	inline value_ptr<T> &value_ptr<T>::operator =(std::nullptr_t rhs)
	{
		mPtr = rhs;
		return *this;
	}

	template <typename T>
	inline value_ptr<T> &value_ptr<T>::operator =(const T& rhs)
	{
		if (mPtr)
			*mPtr = rhs;
		else
			mPtr = std::make_unique<T>(rhs);

		return *this;
	}

	template <typename T>
	inline value_ptr<T> &value_ptr<T>::operator =(T&& rhs)
	{
		if (mPtr)
			*mPtr = std::move(rhs);
		else
			mPtr = std::make_unique<T>(std::move(rhs));

		return *this;
	}

	template <typename T>
	inline value_ptr<T> &value_ptr<T>::operator =(const value_ptr<T>& rhs)
	{
		if (rhs)
			return (*this = *rhs);
		else
			return (*this = nullptr);
	}

	template <typename T>
	inline value_ptr<T> &value_ptr<T>::operator =(value_ptr<T>&& rhs)
	{
		mPtr = std::move(rhs.mPtr);
		return *this;
	}

	template <typename T>
	inline bool value_ptr<T>::operator ==(const T& rhs) const
	{
		return mPtr ? (*mPtr == rhs) : false;
	}

	template <typename T>
	inline bool value_ptr<T>::operator !=(const T& rhs) const
	{
		return mPtr ? (*mPtr != rhs) : true;
	}

	template <typename T>
	inline bool value_ptr<T>::operator ==(const value_ptr& rhs) const
	{
		return
			mPtr ?
				(rhs.mPtr ? (*mPtr == *rhs.mPtr) : false) :
				!bool(rhs.mPtr);
	}

	template <typename T>
	inline bool value_ptr<T>::operator !=(const value_ptr& rhs) const
	{
		return
			mPtr ?
				(rhs.mPtr ? (*mPtr != *rhs.mPtr) : true) :
				bool(rhs.mPtr);
	}

	template <typename T>
	inline const T &value_ptr<T>::operator *() const&
	{
		return *mPtr;
	}

	template <typename T>
	inline T &value_ptr<T>::operator *() &
	{
		return *mPtr;
	}

	template <typename T>
	inline T &&value_ptr<T>::operator *() &&
	{
		return std::move(*mPtr);
	}

	template <typename T>
	inline const T *value_ptr<T>::operator ->() const
	{
		return mPtr.get();
	}

	template <typename T>
	inline T *value_ptr<T>::operator ->()
	{
		return mPtr.get();
	}

	template <typename T>
	inline size_t value_ptr<T>::hash_code() const
	{
		// Similar to optional<T>'s hash as layout by C++ standard library documentation.
		return
			mPtr ?
				Utils::hasher<std::remove_const_t<T>>()(*mPtr) :
				Utils::hasher<std::nullptr_t>()(nullptr);
	}

	template <typename T>
	inline size_t hash_value(const value_ptr<T>& obj)
	{
		return obj.hash_code();
	}
}

namespace std
{
	template <typename T>
	struct hash<Kros::Utils::value_ptr<T>>
	{
		size_t operator()(const Kros::Utils::value_ptr<T>& obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
