#ifndef Unicorn_Utils_poly_any_hpp
#define Unicorn_Utils_poly_any_hpp

#include <memory>

namespace Unicorn
{
namespace Utils
{
	// TODO: Rename to poly_any.

	/*!
		\brief A container for polymorphic types with value semantics.

		\tparam T The base type of objects to be contained.
	*/
	template <typename T>
	class poly
	{
		template<typename U>
		friend class poly;

		public:
			poly() = delete;

			/*!
				\brief Copy Construtor

				\param other The initial value.
			*/
			poly(const poly<T> &other) :
				mValue(other.mValue->clone())
			{
			}

			/*!
				\brief Move Construtor

				\param other The initial value.
			*/
			poly(poly<T> &&other) :
				mValue(std::move(other.mValue))
			{
			}

			/*!
				\brief Construct/Implicit Cast

				\param value The initial value.
			*/
			poly(const T &value) :
				mValue((T*)value.clone())
			{
			}

			/*!
				\brief Construct/Implicit Cast

				\param value The initial value.
			*/
			poly(T &&value) :
				mValue((T*)std::move(value).clone())
			{
			}

			/*!
				\brief Construct

				\param value A unique pointer to the initial value.
			*/
			template <typename U>
			explicit poly(std::unique_ptr<U> &&value) :
				mValue(std::move(value))
			{
			}

			/*!
				\brief Construct/Implicit Cast

				\param other The initial value.
			*/
			template <typename U>
			poly(const poly<U> &other) :
				mValue(other.mValue->clone())
			{
			}

			/*!
				\brief Construct/Implicit Cast

				\param other The initial value.
			*/
			template <typename U>
			poly(poly<U> &&other) :
				mValue(std::move(other.mValue))
			{
			}

			//! Implicit Cast
			operator const T &() const&
			{
				return *mValue;
			}

			explicit operator const T &() &
			{
				return *mValue;
			}

			explicit operator const T &() &&
			{
				return *mValue;
			}

			//! Implicit Cast
			operator T &() &
			{
				return *mValue;
			}

			explicit operator T &() &&
			{
				return *mValue;
			}

			//! Implicit Cast
			operator T &&() &&
			{
				return std::move(*mValue);
			}

			//! Explicitly access polymorphic value.
			const T &operator*() const
			{
				return *mValue;
			}

			//! Explicitly access polymorphic value.
			T &operator*()
			{
				return *mValue;
			}

			//! Explicitly access member of polymorphic value.
			const T *operator->() const
			{
				return &*mValue;
			}

			//! Explicitly access member of polymorphic value.
			T *operator->()
			{
				return &*mValue;
			}

			//! Compare for equality of polymorphic values.
			template <typename U>
			bool operator==(const poly<U> &other) const
			{
				return **this == *other;
			}

			//! Compare for inequality of polymorphic values.
			template <typename U>
			bool operator!=(const poly<U> &other) const
			{
				return **this != *other;
			}

			//! Compare for less than of polymorphic values.
			template <typename U>
			bool operator<(const poly<U> &other) const
			{
				return **this < *other;
			}

			//! Compare for greater than of polymorphic values.
			template <typename U>
			bool operator>(const poly<U> &other) const
			{
				return **this > *other;
			}

			//! Compare for less than or equality of polymorphic values.
			template <typename U>
			bool operator<=(const poly<U> &other) const
			{
				return **this <= *other;
			}

			//! Compare for greater than or equality of polymorphic values.
			template <typename U>
			bool operator>=(const poly<U> &other) const
			{
				return **this >= *other;
			}

			//! Compare for equality of polymorphic values.
			template <typename U>
			bool operator==(const U &otherValue) const
			{
				return **this == otherValue;
			}

			//! Compare for inequality of polymorphic values.
			template <typename U>
			bool operator!=(const U &otherValue) const
			{
				return **this != otherValue;
			}

			//! Compare for less than of polymorphic values.
			template <typename U>
			bool operator<(const U &otherValue) const
			{
				return **this < otherValue;
			}

			//! Compare for greater than of polymorphic values.
			template <typename U>
			bool operator>(const U &otherValue) const
			{
				return **this > otherValue;
			}

			//! Compare for less than or equality of polymorphic values.
			template <typename U>
			bool operator<=(const U &otherValue) const
			{
				return **this <= otherValue;
			}

			//! Compare for greater than or equality of polymorphic values.
			template <typename U>
			bool operator>=(const U &otherValue) const
			{
				return **this >= otherValue;
			}

			//! Copy Assign (makes a deep copy of polymorphic value)
			poly &operator =(const poly &other)
			{
				mValue = std::unique_ptr<T>(other.mValue->clone());
				return *this;
			}

			//! Move Assign
			poly &operator =(poly &&other)
			{
				mValue = std::move(other.mValue);
				return *this;
			}

			//! Copy Assign (makes a deep copy of polymorphic value)
			poly &operator =(const T &value)
			{
				mValue = std::unique_ptr<T>((T*)value.clone());
				return *this;
			}

			//! Move Assign
			poly &operator =(T &&value)
			{
				mValue = std::unique_ptr<T>((T*)std::move(value).clone());
				return *this;
			}

			//! Swap polymorphic values.
			void swap(poly<T> &other)
			{
				std::swap(mValue, other.mValue);
			}
		private:
			std::unique_ptr<T> mValue;
	};
}
}

namespace std
{
	template<typename T>
	void swap(Unicorn::Utils::poly<T> &left, Unicorn::Utils::poly<T> &right)
	{
		left.swap(right);
	}

	template<typename T>
	struct hash<Unicorn::Utils::poly<T>>
	{
		std::size_t operator()(const Unicorn::Utils::poly<T> &obj) const
		{
			return std::hash<T>()(obj);
		}
	};
}

#endif
