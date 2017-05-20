#ifndef Unicorn_Utils_poly_hpp
#define Unicorn_Utils_poly_hpp

#include <memory>

namespace Unicorn
{
namespace Utils
{
	template <typename T>
	class poly
	{
		template<typename U>
		friend class poly;

		public:
			poly() = delete;

			poly(const T &value) :
				mValue((T*)value.clone())
			{
			}

			poly(T &&value) :
				mValue((T*)value.move_clone())
			{
			}

			template <typename U>
			explicit poly(std::unique_ptr<U> &&value) :
				mValue(std::move(value))
			{
			}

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

			poly &operator =(const T &value)
			{
				mValue = (T*)value.clone();
				return *this;
			}

			poly &operator =(T &&value)
			{
				mValue = (T*)std::move(value).move_clone();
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
