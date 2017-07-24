#ifndef Unicorn_Utils_poly_hpp
#define Unicorn_Utils_poly_hpp

#include <memory>

namespace Unicorn
{
namespace Utils
{
	/*!
		\brief A container for polymorphic types with value semantics.

		\param T The base type of objects to be contained.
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

			operator const T &() const
			{
				return *mValue;
			}

			operator T &()
			{
				return *mValue;
			}

			const T &operator*() const
			{
				return *mValue;
			}

			T &operator*()
			{
				return *mValue;
			}

			const T *operator->() const
			{
				return &*mValue;
			}

			T *operator->()
			{
				return &*mValue;
			}

			template <typename U>
			bool operator==(const poly<U> &other)
			{
				return *mValue == *(other.mValue);
			}

			template <typename U>
			bool operator!=(const poly<U> &other)
			{
				return *mValue != *(other.mValue);
			}

			template <typename U>
			bool operator<(const poly<U> &other)
			{
				return *mValue < *(other.mValue);
			}

			template <typename U>
			bool operator>(const poly<U> &other)
			{
				return *mValue > *(other.mValue);
			}

			template <typename U>
			bool operator<=(const poly<U> &other)
			{
				return *mValue <= *(other.mValue);
			}

			template <typename U>
			bool operator>=(const poly<U> &other)
			{
				return *mValue >= *(other.mValue);
			}

			template <typename U>
			bool operator==(const U &otherValue)
			{
				return *mValue == otherValue;
			}

			template <typename U>
			bool operator!=(const U &otherValue)
			{
				return *mValue != otherValue;
			}

			template <typename U>
			bool operator<(const U &otherValue)
			{
				return *mValue < otherValue;
			}

			template <typename U>
			bool operator>(const U &otherValue)
			{
				return *mValue > otherValue;
			}

			template <typename U>
			bool operator<=(const U &otherValue)
			{
				return *mValue <= otherValue;
			}

			template <typename U>
			bool operator>=(const U &otherValue)
			{
				return *mValue >= otherValue;
			}

			poly &operator =(const poly &other)
			{
				mValue = other.mValue->clone_unique();
				return *this;
			}

			poly &operator =(poly &&other)
			{
				mValue = std::move(other.mValue);
				return *this;
			}

			poly &operator =(const T &value)
			{
				mValue = (T*)value.clone();
				return *this;
			}

			poly &operator =(T &&value)
			{
				mValue = (T*)std::move(value).clone();
				return *this;
			}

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
