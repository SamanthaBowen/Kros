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

#ifndef Kros_Utils_Casts_hpp
#define Kros_Utils_Casts_hpp

#include <memory>

namespace Kros::Utils
{
	namespace detail
	{
		template <typename T>
		struct SmartExplicitCaster
		{
			constexpr SmartExplicitCaster() = default;

			template <typename U>
			constexpr T operator()(U &&obj) const
			{
				return T(std::forward<U>(obj));
			}
		};

		template <typename T>
		struct SmartExplicitCaster<std::shared_ptr<T>>
		{
			constexpr SmartExplicitCaster() = default;

			template <typename U>
			constexpr std::shared_ptr<T> operator()(const std::shared_ptr<U> &obj) const
			{
				return std::dynamic_pointer_cast<T>(obj);
			}

			template <typename U>
			constexpr std::shared_ptr<T> operator()(std::shared_ptr<U> &&obj) const
			{
				return std::dynamic_pointer_cast<T>(std::move(obj));
			}
		};

		template <typename T>
		struct CheckedDynamicCaster;

		template <typename T>
		struct CheckedDynamicCaster<T*>
		{
			constexpr CheckedDynamicCaster() = default;

			template <typename U>
			constexpr T *operator()(U *obj) const
			{
				if (auto result = dynamic_cast<T*>(obj))
					return result;
				else
					throw std::bad_cast();
			}
		};

		template <typename T>
		struct CheckedDynamicCaster<T&>
		{
			constexpr CheckedDynamicCaster() = default;

			template <typename U>
			constexpr T &operator()(U &obj) const
			{
				return *CheckedDynamicCaster<T*>()(&obj);
			}
		};

		template <typename T>
		struct NullableCheckedDynamicCaster;

		template <typename T>
		struct NullableCheckedDynamicCaster<T*>
		{
			constexpr NullableCheckedDynamicCaster() = default;

			template <typename U>
			constexpr T *operator()(U *obj) const
			{
				if (obj == nullptr)
					return nullptr;
				else if (auto result = dynamic_cast<T*>(obj))
					return result;
				else
					throw std::bad_cast();
			}
		};

		template <typename T>
		struct NullableCheckedDynamicCaster<T&> :
			public CheckedDynamicCaster<T&>
		{
			constexpr NullableCheckedDynamicCaster() = default;
		};

		template <typename T, typename U, typename Enable = void>
		struct TempStaticCaster;

		template <typename T, typename U, typename Enable = void>
		struct is_static_castable :
			public std::false_type
		{
		};

		template <typename T, typename U>
		struct is_static_castable
		<
			T, U,
			std::void_t<decltype(static_cast<T>(std::declval<U>()))>
		> :
			public std::true_type
		{
		};

		template <typename T, typename U>
		struct TempStaticCaster<T, U, std::enable_if_t<is_static_castable<const T&, U>::value>>
		{
			constexpr TempStaticCaster() = default;

			constexpr const T& operator()(U&& obj) const
			{
				return static_cast<const T&>(std::forward<U>(obj));
			}
		};

		template <typename T, typename U>
		struct TempStaticCaster
		<
			T, U,
			std::enable_if_t
			<
				!is_static_castable<const T&, U>::value and
				is_static_castable<T, U>::value
			>
		>
		{
			constexpr TempStaticCaster() = default;

			constexpr T operator()(U&& obj) const
			{
				return static_cast<T>(std::forward<U>(obj));
			}
		};
	}

	/*!
		\brief Cast the argument to a type using only implicit cast operators.

		\tparam T The type to cast the object to.
	*/
	template <typename T>
	inline T implicit_cast(T obj)
	{
		return obj;
	}

	/*!
		\brief Cast the argument to a type using only implicit cast operators.

		\tparam T The type to cast the object to.
	*/
	template <typename T>
	inline std::shared_ptr<T> implicit_pointer_cast(std::shared_ptr<T> obj)
	{
		return obj;
	}

	/*!
		\brief Cast the argument to a type using dynamic_cast, throwing an exception if the cast fails.

		Unlike dynamic_cast, this throws an exception even if casting between pointer types, not just reference types.

		\tparam T The type to cast the object to.
	*/
	template <typename T, typename U>
	inline T checked_dynamic_cast(U obj)
	{
		return detail::CheckedDynamicCaster<T>()(obj);
	}

	/*!
		\brief Cast the argument to a type using dynamic_cast, throwing an exception if the cast fails and the argument is not null.

		Unlike dynamic_cast, this throws an exception even if casting between pointer types, not just reference types.
		Unlike checked_dynamic_cast, this will not throw an exception if casting between pointer types and the argument is nullptr.

		\tparam T The type to cast the object to.
	*/
	template <typename T, typename U>
	inline T nullable_checked_dynamic_cast(U obj)
	{
		return detail::NullableCheckedDynamicCaster<T>()(obj);
	}

	/*!
		\brief Cast the argument to a type using dynamic_pointer_cast, throwing an exception if the cast fails.

		\tparam T The type to cast the object to.
	*/
	template <typename T, typename U>
	inline std::shared_ptr<T> checked_dynamic_pointer_cast(std::shared_ptr<U> ptr)
	{
		if (auto result = std::dynamic_pointer_cast<T>(std::move(ptr)))
			return result;
		else
			throw std::bad_cast();
	}

	/*!
		\brief Cast the argument to a type similarly to dynamic_pointer_cast, throwing an exception if the cast fails.

		\tparam T The type to cast the object to.
	*/
	template <typename T, typename U>
	inline std::unique_ptr<T> checked_dynamic_pointer_cast(std::unique_ptr<U> &&ptr)
	{
		return std::unique_ptr<T>(checked_dynamic_cast<T*>(ptr.release()));
	}

	template <typename T, typename U>
	inline std::shared_ptr<T> nullable_checked_dynamic_pointer_cast(std::shared_ptr<U> ptr)
	{
		if (ptr)
			return checked_dynamic_pointer_cast<T>(std::move(ptr));
		else
			return nullptr;
	}

	/*!
		\brief Cast the argument to a type similarly to dynamic_pointer_cast, throwing an exception if the cast fails and the argument is not null.

		\tparam T The type to cast the object to.
	*/
	template <typename T, typename U>
	inline std::unique_ptr<T> nullable_checked_dynamic_pointer_cast(std::unique_ptr<U> &&ptr)
	{
		return std::unique_ptr<T>(nullable_checked_dynamic_cast<T*>(ptr.release()));
	}

	/*!
		\brief Cast the argument to a type using dynamic_pointer_cast between smart pointer types, and explicit casts between all other types.

		\tparam T The type to cast the object to.
	*/
	template <typename T, typename U>
	inline T smart_explicit_cast(U &&obj)
	{
		return detail::SmartExplicitCaster<T>()(std::forward<U>(obj));
	}

	/*!
		\brief Use static_cast on the argument to a type suitable for binding to a const lvalue reference to the given type.
	*/
	template <typename T, typename U>
	inline T temp_static_cast(U &&obj)
	{
		return detail::TempStaticCaster<T, U>()(std::forward<U>(obj));
	}
}

#endif
