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

#ifndef Kros_Utils_Poly_poly_flyweight_hpp
#define Kros_Utils_Poly_poly_flyweight_hpp

#include <memory>
#include <boost/flyweight.hpp>

#include "poly_any.hpp"

namespace Kros::Utils
{
	// TODO: clone should not be required?
	/*!
		\ingroup Kros_Cpp_Utils
		\brief A flyweight for objects of polymorphic types.

		T must be equality comparable and have a hash_code member function.
		Since this internally uses poly_any, T must also have a clone member functions.

		\tparam T The base type of objects to be represented.
	*/
	template <typename T>
	class poly_flyweight
	{
		public:
			poly_flyweight() = delete;

			template <typename U>
			poly_flyweight(const poly_flyweight<U> &other);

			poly_flyweight(const T &obj);
			poly_flyweight(T &&obj);

			bool operator ==(const poly_flyweight<T> & other) const;
			bool operator !=(const poly_flyweight<T> &other) const;
			operator const T &() const;

			const T &operator *() const;
			const T *operator ->() const;

			size_t hash_code() const;
			const T &get() const;
		private:
			using cloned_value = std::remove_pointer_t<decltype(std::declval<T>().clone())>;

			boost::flyweight<poly_any<cloned_value>> mInternal;
	};

	template <typename T>
	template <typename U>
	poly_flyweight<T>::poly_flyweight(const poly_flyweight<U> &other) :
		poly_flyweight(other.get())
	{
	}

	template <typename T>
	poly_flyweight<T>::poly_flyweight(const T &obj) :
		mInternal(obj)
	{
	}

	template <typename T>
	poly_flyweight<T>::poly_flyweight(T &&obj) :
		mInternal(std::move(obj))
	{
	}

	template <typename T>
	bool poly_flyweight<T>::operator ==(const poly_flyweight<T> & other) const
	{
		return mInternal == other.mInternal;
	}

	template <typename T>
	bool poly_flyweight<T>::operator !=(const poly_flyweight<T> &other) const
	{
		return mInternal != other.mInternal;
	}

	template <typename T>
	poly_flyweight<T>::operator const T &() const
	{
		return get();
	}

	template <typename T>
	const T &poly_flyweight<T>::operator *() const
	{
		return get();
	}

	template <typename T>
	const T *poly_flyweight<T>::operator ->() const
	{
		return &get();
	}

	template <typename T>
	size_t poly_flyweight<T>::hash_code() const
	{
		return std::hash<decltype(mInternal)>()(mInternal);
	}

	template <typename T>
	const T &poly_flyweight<T>::get() const
	{
		return static_cast<const T &>(mInternal.get().value());
	}
}

namespace std
{
	template<typename T>
	struct hash<Kros::Utils::poly_flyweight<T>>
	{
		std::size_t operator()(const Kros::Utils::poly_flyweight<T> &obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
