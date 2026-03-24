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

#ifndef Kros_Utils_comparable_hpp
#define Kros_Utils_comparable_hpp

#include "equatable.hpp"

namespace Kros::Utils
{
	/*!
		\ingroup Kros_Cpp_Utils
		\brief A base class for polymorphic types that support less-than and greater-than comparisons.

		\tparam T The derived type.
	*/
	template <typename T>
	class comparable :
		public equatable<T>
	{
		public:
			//! \brief Short hand for less_than.
			bool operator <(const T & other) const
			{
				return less_than(other);
			}

			//! \brief Short hand for greater_than.
			bool operator >(const T &other) const
			{
				return greater_than(other);
			}

			//! \brief Short hand for less_than_or_equals.
			bool operator <=(const T & other) const
			{
				return less_than_or_equals(other);
			}

			//! \brief Short hand for greater_than_or_equals.
			bool operator >=(const T &other) const
			{
				return greater_than_or_equals(other);
			}

			using equatable<T>::equals;
			using equatable<T>::not_equals;
			using equatable<T>::hash_code;

			/*!
				\brief Compare for less than.

				\return Whether this is less than other.
			*/
			virtual bool less_than(const T &other) const = 0;

			/*!
				\brief Compare for greater than.

				\return Whether this is greater than other.
			*/
			virtual bool greater_than(const T &other) const
			{
				return !less_than(other) && not_equals(other);
			}

			/*!
				\brief Compare for less than or equals.

				\return Whether this is less than or equal to other.
			*/
			virtual bool less_than_or_equals(const T &other) const
			{
				return less_than(other) || equals(other);
			}

			/*!
				\brief Compare for greater than or equals.

				\return Whether this is greater than or equal to other.
			*/
			virtual bool greater_than_or_equals(const T &other) const
			{
				return !less_than(other);
			}
		protected:
			virtual ~comparable() = default;
	};
}

#endif
