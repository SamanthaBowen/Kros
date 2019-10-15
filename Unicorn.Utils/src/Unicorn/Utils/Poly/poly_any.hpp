#ifndef Unicorn_Utils_Poly_poly_any_hpp
#define Unicorn_Utils_Poly_poly_any_hpp

#include <memory>

namespace Unicorn::Utils
{
	// TODO: Allow empty constructor (either as default constructor or nullptr arg).

	template <typename T>
	class poly_any;

	template <typename T, typename Base>
	const T *any_cast(const poly_any<Base> *obj) noexcept;

	template <typename T, typename Base>
	T *any_cast(poly_any<Base> *obj) noexcept;

	/*!
		\brief A container for polymorphic types with value semantics.

		\tparam T The base type of objects to be contained.
	*/
	template <typename T>
	class poly_any
	{
		template <typename X, typename Y>
		friend const X *Utils::any_cast(const poly_any<Y> *obj) noexcept;

		template <typename X, typename Y>
		friend X *Utils::any_cast(poly_any<Y> *obj) noexcept;

		template<typename U>
		friend class poly_any;

		public:
			poly_any() = delete;

			// TODO: Use `clone_unique` instead of `clone`.
			// TODO: For clonable, have free function `T *clone(T ?)` and use that.

			/*!
				\brief Copy Construtor

				\param other The initial value.
			*/
			poly_any(const poly_any<T> &other) :
				mValue((T*)other.mValue->clone())
			{
			}

			/*!
				\brief Move Construtor

				\param other The initial value.
			*/
			poly_any(poly_any<T> &&other) :
				mValue(std::move(other.mValue))
			{
			}

			/*!
				\brief Construct/Implicit Cast

				\param value The initial value.
			*/
			poly_any(const T &value) :
				mValue((T*)value.clone())
			{
			}

			/*!
				\brief Construct/Implicit Cast

				\param value The initial value.
			*/
			poly_any(T &&value) :
				mValue((T*)std::move(value).clone())
			{
			}

			/*!
				\brief Construct

				\param value A unique pointer to the initial value.
			*/
			template <typename U>
			explicit poly_any(std::unique_ptr<U> &&value) :
				mValue(std::move(value))
			{
			}

			/*!
				\brief Construct/Implicit Cast

				\param other The initial value.
			*/
			template <typename U>
			poly_any(const poly_any<U> &other) :
				mValue(other.mValue->clone())
			{
			}

			/*!
				\brief Construct/Implicit Cast

				\param other The initial value.
			*/
			template <typename U>
			poly_any(poly_any<U> &&other) :
				mValue(std::move(other.mValue))
			{
			}
			
			template <typename U, typename... Args>
			poly_any(std::in_place_type_t<U>, Args &&... args);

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
			bool operator==(const poly_any<U> &other) const
			{
				return **this == *other;
			}

			//! Compare for inequality of polymorphic values.
			template <typename U>
			bool operator!=(const poly_any<U> &other) const
			{
				return **this != *other;
			}

			//! Compare for less than of polymorphic values.
			template <typename U>
			bool operator<(const poly_any<U> &other) const
			{
				return **this < *other;
			}

			//! Compare for greater than of polymorphic values.
			template <typename U>
			bool operator>(const poly_any<U> &other) const
			{
				return **this > *other;
			}

			//! Compare for less than or equality of polymorphic values.
			template <typename U>
			bool operator<=(const poly_any<U> &other) const
			{
				return **this <= *other;
			}

			//! Compare for greater than or equality of polymorphic values.
			template <typename U>
			bool operator>=(const poly_any<U> &other) const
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
			poly_any &operator =(const poly_any &other)
			{
				mValue = std::unique_ptr<T>(other.mValue->clone());
				return *this;
			}

			//! Move Assign
			poly_any &operator =(poly_any &&other)
			{
				mValue = std::move(other.mValue);
				return *this;
			}

			//! Copy Assign (makes a deep copy of polymorphic value)
			poly_any &operator =(const T &value)
			{
				mValue = std::unique_ptr<T>((T*)value.clone());
				return *this;
			}

			//! Move Assign
			poly_any &operator =(T &&value)
			{
				mValue = std::unique_ptr<T>((T*)std::move(value).clone());
				return *this;
			}

			// TODO: get

			//! Swap polymorphic values.
			void swap(poly_any<T> &other)
			{
				std::swap(mValue, other.mValue);
			}
		private:
			std::unique_ptr<T> mValue;
	};

	template <typename T>
	inline size_t hash_value(const poly_any<T> &obj)
	{
		return std::hash<poly_any<T>>()(obj);
	}

	template<typename T>
	void swap(poly_any<T> &lhs, poly_any<T> &rhs)
	{
		lhs.swap(rhs);
	}

	template <typename T, typename Base>
	T any_cast(const poly_any<Base> &obj)
	{
		return dynamic_cast<T>((const Base &)(obj));
	}

	template <typename T, typename Base>
	T any_cast(poly_any<Base> &obj)
	{
		return dynamic_cast<T>((Base &)(obj));
	}

	template <typename T, typename Base>
	T any_cast(poly_any<Base> &&obj)
	{
		return dynamic_cast<T>((Base &&)(std::move(obj)));
	}

	template <typename T, typename Base>
	const T *any_cast(const poly_any<Base> *obj) noexcept
	{
		return dynamic_cast<const T *>(obj->mValue.get());
	}

	template <typename T, typename Base>
	T *any_cast(poly_any<Base> *obj) noexcept
	{
		return dynamic_cast<T *>(obj->mValue.get());
	}

	template <typename T>
	template <typename U, typename... Args>
	inline poly_any<T>::poly_any(std::in_place_type_t<U>, Args &&... args) :
		mValue(std::make_unique<U>(std::forward<Args>(args)...))
	{
	}
}

namespace std
{
	template<typename T>
	struct hash<Unicorn::Utils::poly_any<T>>
	{
		std::size_t operator()(const Unicorn::Utils::poly_any<T> &obj) const
		{
			return std::hash<T>()(obj);
		}
	};
}

#endif
