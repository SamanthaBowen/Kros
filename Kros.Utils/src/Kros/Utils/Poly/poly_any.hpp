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

#ifndef Kros_Utils_Poly_poly_any_hpp
#define Kros_Utils_Poly_poly_any_hpp

#include <memory>

#include "Kros/Utils/Casts.hpp"
#include "detail/poly_any_impl.hpp"

namespace Kros::Utils
{
	namespace detail
	{
		template <typename T>
		struct dummy_wrapper
		{
			T Value;

			template <typename U>
			inline constexpr dummy_wrapper(U &&value) :
				Value(std::forward<U>(value))
			{
			}
		};
	}

	template <typename T>
	class poly_any;

	/*!
		\ingroup Kros_Cpp_Utils
		\brief A container for polymorphic types with value semantics.

		\tparam T The base type of objects to be contained, which must have a clone and hash_code member functions.
	*/
	template <typename T>
	class poly_any :
		public detail::poly_any_impl<T>
	{
		template<typename U>
		friend class poly_any;

		public:
			//! \brief Construct an empty poly_any.
			constexpr poly_any();

			/*!
				\brief Copy Construtor

				\param other The initial value.
			*/
			poly_any(const poly_any<T> &other);

			/*!
				\brief Move Construtor

				\param other The initial value.
			*/
			poly_any(poly_any<T> &&other);

			/*!
				\brief Construct/Implicit Cast

				\param value The initial value.
			*/
			poly_any(const T &value);

			/*!
				\brief Construct/Implicit Cast

				\param value The initial value.
			*/
			poly_any(T &&value);

			/*!
				\brief Construct

				\param value A unique pointer to the initial value.
			*/
			template <typename U>
			explicit poly_any(std::unique_ptr<U> &&value);

			// TODO: Merge implicit and explicit casts using C++20 explicit(!std::is_convertible_v<U*, T*>).

			/*!
				\brief Construct/Implicit Cast

				\param other The initial value.
			*/
			template <typename U>
			poly_any(detail::dummy_wrapper<const poly_any<U> &> other);

			/*!
				\brief Construct/Implicit Cast

				\param other The initial value.
			*/
			template <typename U>
			poly_any(detail::dummy_wrapper<poly_any<U> &&> other);

			template <typename U>
			explicit poly_any(const poly_any<U> &other);

			template <typename U>
			explicit poly_any(poly_any<U> &&other);
			
			/*!
				\brief In place construct.

				\param tag The tag to specify what type of value to construct.
				\param args The arguments to pass to the value constructor.
			*/
			template <typename U, typename... Args>
			poly_any(std::in_place_type_t<U> tag, Args &&... args);

			constexpr explicit operator bool() const;

			operator const T &() const&;	//!< Implicit Cast
			explicit operator const T &() &;
			explicit operator const T &() &&;
			operator T &() &;				//!< Implicit Cast
			explicit operator T &() &&;
			operator T &&() &&;				//!< Implicit Cast

			poly_any &operator =(const poly_any &other);	//!< Copy Assign (makes a deep copy of polymorphic value)
			poly_any &operator =(poly_any &&other);			//!< Move Assign
			poly_any &operator =(const T &value);			//!< Copy Assign (makes a deep copy of polymorphic value)
			poly_any &operator =(T &&value);				//!< Move Assign

			void swap(poly_any<T> &other);					//!< Swap polymorphic values.
	};

	template <typename T>
	inline constexpr poly_any<T>::operator bool() const
	{
		return detail::poly_any_impl<T>::has_value();
	}

	template <typename T>
	inline size_t hash_value(const poly_any<T> &obj)
	{
		return obj.hash_code();
	}

	template<typename T>
	void swap(poly_any<T> &lhs, poly_any<T> &rhs)
	{
		lhs.swap(rhs);
	}

	template <typename T, typename Base>
	T any_cast(const detail::poly_any_impl<Base> &obj)
	{
		// TODO: Throw bad_poly_any_cast on failure.
		return dynamic_cast<T>(obj.value());
	}

	template <typename T, typename Base>
	T any_cast(detail::poly_any_impl<Base> &obj)
	{
		// TODO: Throw bad_poly_any_cast on failure.
		return dynamic_cast<T>(obj.value());
	}

	template <typename T, typename Base>
	T any_cast(detail::poly_any_impl<Base> &&obj)
	{
		// TODO: Throw bad_poly_any_cast on failure.
		return dynamic_cast<T>(std::move(obj).value());
	}

	template <typename T, typename Base>
	const T *any_cast(const detail::poly_any_impl<Base> *obj) noexcept
	{
		return dynamic_cast<const T *>(obj->value_ptr());
	}

	template <typename T, typename Base>
	T *any_cast(detail::poly_any_impl<Base> *obj) noexcept
	{
		return dynamic_cast<T *>(obj->value_ptr());
	}

	template <typename T>
	inline constexpr poly_any<T>::poly_any() :
		detail::poly_any_impl<T>(nullptr)
	{
	}

	template <typename T>
	inline poly_any<T>::poly_any(const poly_any<T> &other) :
		detail::poly_any_impl<T>(other.has_value() ? std::unique_ptr<T>(other.value().clone()) : nullptr)
	{
	}

	template <typename T>
	inline poly_any<T>::poly_any(poly_any<T> &&other) :
		detail::poly_any_impl<T>(std::move(other.mValue))
	{
	}

	template <typename T>
	inline poly_any<T>::poly_any(const T &value) :
		detail::poly_any_impl<T>(value)
	{
	}

	template <typename T>
	inline poly_any<T>::poly_any(T &&value) :
		detail::poly_any_impl<T>(std::move(value))
	{
	}

	template <typename T>
	template <typename U>
	inline poly_any<T>::poly_any(std::unique_ptr<U> &&value) :
		detail::poly_any_impl<T>(nullable_checked_dynamic_pointer_cast<T>(std::move(value)))
	{
	}

	template <typename T>
	template <typename U>
	inline poly_any<T>::poly_any(detail::dummy_wrapper<const poly_any<U> &> other) :
		detail::poly_any_impl<T>(other.has_value() ? std::unique_ptr<T>(other.Value.value().clone()) : nullptr)
	{
	}

	template <typename T>
	template <typename U>
	inline poly_any<T>::poly_any(detail::dummy_wrapper<poly_any<U> &&> other) :
		detail::poly_any_impl<T>(std::move(other.Value.mValue))
	{
	}

	template <typename T>
	template <typename U>
	inline poly_any<T>::poly_any(const poly_any<U> &other) :
		detail::poly_any_impl<T>(other.has_value() ? std::unique_ptr<T>(nullable_checked_dynamic_cast<T*>(other.value().clone())) : nullptr)
	{
	}

	template <typename T>
	template <typename U>
	inline poly_any<T>::poly_any(poly_any<U> &&other) :
		detail::poly_any_impl<T>(nullable_checked_dynamic_pointer_cast<T>(std::move(other.mValue)))
	{
	}

	template <typename T>
	template <typename U, typename... Args>
	inline poly_any<T>::poly_any(std::in_place_type_t<U> tag, Args &&... args) :
		detail::poly_any_impl<T>(tag, std::forward<Args>(args)...)
	{
	}

	template <typename T>
	inline poly_any<T>::operator const T &() const&
	{
		return detail::poly_any_impl<T>::value();
	}

	template <typename T>
	inline poly_any<T>::operator const T &() &
	{
		return detail::poly_any_impl<T>::value();
	}

	template <typename T>
	inline poly_any<T>::operator const T &() &&
	{
		return detail::poly_any_impl<T>::value();
	}

	template <typename T>
	inline poly_any<T>::operator T &() &
	{
		return detail::poly_any_impl<T>::value();
	}

	template <typename T>
	inline poly_any<T>::operator T &() &&
	{
		return detail::poly_any_impl<T>::value();
	}

	template <typename T>
	inline poly_any<T>::operator T &&() &&
	{
		return std::move(*this).value();
	}

	template <typename T>
	inline poly_any<T> &poly_any<T>::operator =(const poly_any &other)
	{
		detail::poly_any_impl<T>::assign(other.has_value() ? std::unique_ptr<T>(other.value().clone()) : nullptr);
		return *this;
	}

	template <typename T>
	inline poly_any<T> &poly_any<T>::operator =(poly_any &&other)
	{
		swap(other);
		return *this;
	}

	template <typename T>
	inline poly_any<T> &poly_any<T>::operator =(const T &value)
	{
		detail::poly_any_impl<T>::assign(value);
		return *this;
	}

	template <typename T>
	inline poly_any<T> &poly_any<T>::operator =(T &&value)
	{
		detail::poly_any_impl<T>::assign(std::move(value));
		return *this;
	}

	template <typename T>
	inline void poly_any<T>::swap(poly_any<T> &other)
	{
		std::swap(detail::poly_any_impl<T>::mValue, other.mValue);
	}
}

namespace std
{
	template<typename T>
	struct hash<Kros::Utils::poly_any<T>>
	{
		std::size_t operator()(const Kros::Utils::poly_any<T> &obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
