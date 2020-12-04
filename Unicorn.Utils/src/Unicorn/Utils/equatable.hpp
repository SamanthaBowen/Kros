#ifndef Unicorn_Utils_equatable_hpp
#define Unicorn_Utils_equatable_hpp

namespace Unicorn::Utils
{
	/*!
		\ingroup Unicorn_Cpp_Utils
		\brief A base class for equality comparable and hashable polymorphic types.

		\tparam T The derived type.
	*/
	template <typename T>
	class equatable
	{
		public:
			//! \brief Short hand for equals.
			bool operator ==(const T &other) const
			{
				return equals(other);
			}

			//! \brief Short hand for not_equals.
			bool operator !=(const T &other) const
			{
				return not_equals(other);
			}

			/*!
				\brief Compare for equality.

				\return Whether this and other are equal.
			*/
			virtual bool equals(const T &other) const = 0;

			/*!
				\brief Compare for inequality.

				\return Whether this and other are not equal.
			*/
			virtual bool not_equals(const T &other) const
			{
				return !equals(other);
			}

			/*!
				\brief Calculate the hash of this object.

				\return The hash of this object.
			*/
			virtual std::size_t hash_code() const = 0;
		protected:
			virtual ~equatable() = default;
	};

	template <typename T>
	bool equatable<T>::equals(const T &other) const
	{
		throw std::logic_error("You need to override equals. This implementation only exists as a workaround for an internal issue.");
	}
}

namespace std
{
	template<typename T>
	struct hash<Unicorn::Utils::equatable<T>>
	{
		std::size_t operator()(const Unicorn::Utils::equatable<T> &obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
