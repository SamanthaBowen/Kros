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

#ifndef Kros_Utils_equatable_hpp
#define Kros_Utils_equatable_hpp

namespace Kros::Utils
{
	/*!
		\ingroup Kros_Cpp_Utils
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
			bool not_equals(const T &other) const;

			/*!
				\brief Calculate the hash of this object.

				\return The hash of this object.
			*/
			virtual std::size_t hash_code() const = 0;
		protected:
			virtual ~equatable() = default;
	};

	template <typename T>
	inline bool equatable<T>::not_equals(const T &other) const
	{
		return !equals(other);
	}
}

namespace std
{
	template<typename T>
	struct hash<Kros::Utils::equatable<T>>
	{
		std::size_t operator()(const Kros::Utils::equatable<T> &obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
