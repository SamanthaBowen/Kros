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

#ifndef Kros_Utils_collection_hpp
#define Kros_Utils_collection_hpp

namespace Kros::Utils
{
	namespace detail
	{
		struct Dummy {};

		template <typename T>
		struct Requirement
		{
			using type = T;

			// Implicit Conversion
			constexpr Requirement(const Dummy &d) {}
		};

		template <typename C>
		void reserve(C &c, size_t newCapacity, ...)
		{
		}

		template <typename C>
		auto reserve(C &c, size_t newCapacity, Requirement<decltype( std::declval<C>().reserve(size_t()) )> d = decltype(d)()) ->
			typename decltype(d)::type
		{
			return c.reserve(newCapacity);
		}

		template <typename C, typename I>
		auto push_back_or_insert(C &c, const I &i, Requirement<decltype( std::declval<C>().push_back(std::declval<I>()) )> d = decltype(d)()) ->
			typename decltype(d)::type
		{
			return c.push_back(i);
		}

		template <typename C, typename I>
		auto push_back_or_insert(C &c, const I &i, Requirement<decltype( std::declval<C>().insert(std::declval<I>()) )> d = decltype(d)()) ->
			typename decltype(d)::type
		{
			return c.insert(i);
		}
	}

	/*!
		\brief Hint that collection could hold up to newCapacity elements.

		If collection has a reserve member function, this will call that function.
	*/
	template <typename C>
	void reserve(C &collection, size_t newCapacity)
	{
		detail::reserve(collection, newCapacity, detail::Dummy());
	}

	/*!
		\brief Add item to collection using either push_back or insert.

		If collection has a push_back member function, this will call that function.
		If collection has a insert member function, this will call that function.
	*/
	template <typename C, typename I>
	void push_back_or_insert(C &collection, const I &item)
	{
		detail::push_back_or_insert(collection, item, detail::Dummy());
	}
}

#endif
