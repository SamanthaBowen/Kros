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

#ifndef Kros_Utils_Poly_detail_poly_any_impl_hpp
#define Kros_Utils_Poly_detail_poly_any_impl_hpp

#include <memory>

#include "../bad_poly_any_cast.hpp"

namespace Kros::Utils
{
	template <typename T>
	class poly_any;
}

namespace Kros::Utils::detail
{
	template <typename T>
	class poly_any_impl
	{
		template <typename U>
		friend class Utils::poly_any;

		public:
			const T &operator*() const&;	//!< Explicitly access polymorphic value.
			T &operator*() &;				//!< Explicitly access polymorphic value.
			T &&operator*() &&;				//!< Explicitly access polymorphic value.
			const T *operator->() const;	//!< Explicitly access member of polymorphic value.
			T *operator->();				//!< Explicitly access member of polymorphic value.

			//! Compare for equality of polymorphic values.
			template <typename U>
			bool operator==(const poly_any_impl<U> &other) const;

			//! Compare for inequality of polymorphic values.
			template <typename U>
			bool operator!=(const poly_any_impl<U> &other) const;

			// TODO: Replace <, >, <=, and >= with <=>

			//! Compare for less than of polymorphic values.
			template <typename U>
			bool operator<(const poly_any_impl<U> &other) const
			{
				if (!has_value() or !other.has_value())
					return false;
				else
					return **this < *other;
			}

			//! Compare for greater than of polymorphic values.
			template <typename U>
			bool operator>(const poly_any_impl<U> &other) const
			{
				if (!has_value() or !other.has_value())
					return false;
				else
					return **this > *other;
			}

			//! Compare for less than or equality of polymorphic values.
			template <typename U>
			bool operator<=(const poly_any_impl<U> &other) const
			{
				if (!has_value())
					return !other.has_value();
				else if (other.has_value())
					return **this <= *other;
				else
					return false;
			}

			//! Compare for greater than or equality of polymorphic values.
			template <typename U>
			bool operator>=(const poly_any_impl<U> &other) const
			{
				if (!has_value())
					return !other.has_value();
				else if (other.has_value())
					return **this >= *other;
				else
					return false;
			}

			//! Compare for equality of polymorphic values.
			template <typename U>
			bool operator==(const U &otherValue) const;

			//! Compare for inequality of polymorphic values.
			template <typename U>
			bool operator!=(const U &otherValue) const;

			// TODO: Replace <, >, <=, and >= with <=>

			//! Compare for less than of polymorphic values.
			template <typename U>
			bool operator<(const U &otherValue) const
			{
				if (has_value())
					return **this < otherValue;
				else
					return false;
					
			}

			//! Compare for greater than of polymorphic values.
			template <typename U>
			bool operator>(const U &otherValue) const
			{
				if (has_value())
					return **this > otherValue;
				else
					return false;
			}

			//! Compare for less than or equality of polymorphic values.
			template <typename U>
			bool operator<=(const U &otherValue) const
			{
				if (has_value())
					return **this <= otherValue;
				else
					return false;
			}

			//! Compare for greater than or equality of polymorphic values.
			template <typename U>
			bool operator>=(const U &otherValue) const
			{
				if (has_value())
					return **this >= otherValue;
				else
					return false;
			}

			constexpr size_t hash_code() const;
			constexpr bool has_value() const;
			const T &value() const&;
			T &value() &;
			T &&value() &&;
			const T *value_ptr() const;
			T *value_ptr();
		private:
			std::unique_ptr<T> mValue;

			explicit poly_any_impl(const T &value);
			explicit poly_any_impl(T &&value);

			constexpr explicit poly_any_impl(std::nullptr_t value);
			constexpr explicit poly_any_impl(std::unique_ptr<T> value);
			
			template <typename U, typename... Args>
			poly_any_impl(std::in_place_type_t<U>, Args &&... args);

			template <typename U>
			void assign(const U &value);

			template <typename U>
			void assign(U &&value);

			template <typename U>
			void assign(std::unique_ptr<U> value);

			template <typename U>
			void swap_impl(std::unique_ptr<U> &value);
	};

	template <typename T>
	inline poly_any_impl<T>::poly_any_impl(const T &value) :
		mValue(value.clone_unique())
	{
	}

	template <typename T>
	inline poly_any_impl<T>::poly_any_impl(T &&value) :
		mValue(std::move(value).clone_unique())
	{
	}

	template <typename T>
	inline constexpr poly_any_impl<T>::poly_any_impl(std::nullptr_t value) :
		mValue(value)
	{
	}

	template <typename T>
	inline constexpr poly_any_impl<T>::poly_any_impl(std::unique_ptr<T> value) :
		mValue(std::move(value))
	{
	}

	template <typename T>
	template <typename U, typename... Args>
	inline poly_any_impl<T>::poly_any_impl(std::in_place_type_t<U>, Args &&... args) :
		mValue(std::make_unique<U>(std::forward<Args>(args)...))
	{
	}

	template <typename T>
	inline const T &poly_any_impl<T>::operator*() const&
	{
		return *mValue;
	}

	template <typename T>
	inline T &poly_any_impl<T>::operator*() &
	{
		return *mValue;
	}

	template <typename T>
	inline T &&poly_any_impl<T>::operator*() &&
	{
		return std::move(*mValue);
	}

	template <typename T>
	inline const T *poly_any_impl<T>::operator->() const
	{
		return mValue.get();
	}

	template <typename T>
	inline T *poly_any_impl<T>::operator->()
	{
		return mValue.get();
	}

	template <typename T>
	template <typename U>
	inline bool poly_any_impl<T>::operator==(const poly_any_impl<U> &other) const
	{
		if (!has_value())
			return !other.has_value();
		else if (other.has_value())
			return **this == *other;
		else
			return false;
	}

	template <typename T>
	template <typename U>
	inline bool poly_any_impl<T>::operator!=(const poly_any_impl<U> &other) const
	{
		if (!has_value())
			return other.has_value();
		else if (other.has_value())
			return **this != *other;
		else
			return true;
	}

	template <typename T>
	template <typename U>
	inline bool poly_any_impl<T>::operator==(const U &otherValue) const
	{
		if (has_value())
			return **this == otherValue;
		else
			return false;
	}

	template <typename T>
	template <typename U>
	inline bool poly_any_impl<T>::operator!=(const U &otherValue) const
	{
		if (has_value())
			return **this != otherValue;
		else
			return true;
	}

	template <typename T>
	constexpr size_t poly_any_impl<T>::hash_code() const
	{
		if (has_value())
			return std::hash<T>()(value());
		else
			return std::hash<std::nullptr_t>()(nullptr);
	}

	template <typename T>
	inline constexpr bool poly_any_impl<T>::has_value() const
	{
		return mValue != nullptr;
	}

	template <typename T>
	inline const T &poly_any_impl<T>::value() const&
	{
		if (has_value())
			return *mValue;
		else
			throw bad_poly_any_cast("Empty poly_any cast");
	}

	template <typename T>
	inline T &poly_any_impl<T>::value() &
	{
		if (has_value())
			return *mValue;
		else
			throw bad_poly_any_cast("Empty poly_any cast");
	}

	template <typename T>
	inline T &&poly_any_impl<T>::value() &&
	{
		if (has_value())
			return std::move(*mValue);
		else
			throw bad_poly_any_cast("Empty poly_any.");
	}

	template <typename T>
	inline const T *poly_any_impl<T>::value_ptr() const
	{
		return mValue.get();
	}

	template <typename T>
	inline T *poly_any_impl<T>::value_ptr()
	{
		return mValue.get();
	}

	template <typename T>
	template <typename U>
	inline void poly_any_impl<T>::assign(const U &value)
	{
		mValue = std::unique_ptr<T>((T*)value.clone());
	}

	template <typename T>
	template <typename U>
	inline void poly_any_impl<T>::assign(U &&value)
	{
		mValue = std::unique_ptr<T>((T*)std::move(value).clone());
	}

	template <typename T>
	template <typename U>
	inline void poly_any_impl<T>::assign(std::unique_ptr<U> value)
	{
		mValue = std::move(value);
	}

	template <typename T>
	template <typename U>
	inline void poly_any_impl<T>::swap_impl(std::unique_ptr<U> &value)
	{
		std::swap(mValue, value);
	}
}

#endif
