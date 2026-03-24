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

#ifndef Kros_Core_Symbolic_Nullable_hpp
#define Kros_Core_Symbolic_Nullable_hpp

#include <optional>

namespace Kros::Core
{
	template <typename T>
	class Nullable
	{
		public:
			Nullable(std::nullptr_t other);
			Nullable(T other);
			explicit Nullable(std::optional<T> other);

			operator const std::optional<T>&() const&;
			operator std::optional<T>() &&;

			bool operator ==(const Nullable& rhs) const;
			bool operator !=(const Nullable& rhs) const;

			const T& operator *() const;
			const T* operator ->() const;

			bool is_notnull() const;

			const T& value() const&;
			T& value() &;
			T&& value() &&;
		private:
			std::optional<T> mValue;
	};

	template <typename T>
	inline Nullable<T>::Nullable(std::nullptr_t other) :
		mValue(std::nullopt)
	{
	}

	template <typename T>
	inline Nullable<T>::Nullable(T other) :
		mValue(std::move(other))
	{
	}

	template <typename T>
	inline Nullable<T>::Nullable(std::optional<T> other) :
		mValue(std::move(other))
	{
	}

	template <typename T>
	Nullable<T>::operator const std::optional<T>&() const&
	{
		return mValue;
	}

	template <typename T>
	Nullable<T>::operator std::optional<T>() &&
	{
		return std::move(mValue);
	}

	template <typename T>
	inline bool Nullable<T>::operator ==(const Nullable& rhs) const
	{
		return mValue == rhs.mValue;
	}

	template <typename T>
	inline bool Nullable<T>::operator !=(const Nullable& rhs) const
	{
		return mValue != rhs.mValue;
	}

	template <typename T>
	inline const T& Nullable<T>::operator *() const
	{
		return *mValue;
	}

	template <typename T>
	inline const T* Nullable<T>::operator ->() const
	{
		return &*mValue;
	}

	template <typename T>
	bool Nullable<T>::is_notnull() const
	{
		return mValue.has_value();
	}

	template <typename T>
	inline const T& Nullable<T>::value() const&
	{
		return mValue.value();
	}

	template <typename T>
	inline T& Nullable<T>::value() &
	{
		return mValue.value();
	}

	template <typename T>
	inline T&& Nullable<T>::value() &&
	{
		return std::move(mValue).value();
	}
};

#endif
