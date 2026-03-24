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

#ifndef Kros_Utils_ObservableContainers_observable_list_hpp
#define Kros_Utils_ObservableContainers_observable_list_hpp

#include <list>

#include "observable_sequence_container.hpp"

namespace Kros::Utils::ObservableContainers
{
	/*!
		\brief Similar to std::list, but has a changed event that can be handled.
	*/
	template <typename T, typename Allocator = std::allocator<T>>
	class observable_list :
		public observable_sequence_container<std::list<T, Allocator>>
	{
		public:
			using container_type = typename observable_sequence_container<std::list<T, Allocator>>::container_type;
			using value_type = typename observable_sequence_container<container_type>::value_type;
			using size_type = typename observable_sequence_container<container_type>::size_type;
			using const_reference = typename observable_sequence_container<container_type>::const_reference;
			using const_iterator = typename observable_sequence_container<container_type>::const_iterator;
			using const_reverse_iterator = typename observable_sequence_container<container_type>::const_reverse_iterator;

			using removed_items = typename observable_sequence_container<container_type>::removed_items;
			using added_items = typename observable_sequence_container<container_type>::added_items;

			inline observable_list() : observable_sequence_container<container_type>() {}
			inline observable_list(observable_sequence_container<container_type> &&obj) : observable_sequence_container<container_type>(std::move(obj)) {}
			inline observable_list(const container_type &container) : observable_sequence_container<container_type>(container) {}
			inline observable_list(container_type &&container) : observable_sequence_container<container_type>(std::move(container)) {}
			inline observable_list(std::initializer_list<value_type> ilist) : observable_sequence_container<container_type>(ilist) {}

			void clear() noexcept;

			const_iterator insert(const_iterator pos, const T &value);
			const_iterator insert(const_iterator pos, T &&value);
			const_iterator insert(const_iterator pos, size_type count, const T &value);
			const_iterator insert(const_iterator pos, std::initializer_list<T> ilist);

			template <typename InputIt>
			const_iterator insert(const_iterator pos, InputIt first, InputIt last);

			template <typename... Args>
			const_iterator emplace(const_iterator pos, Args&&... args);

			const_iterator erase(const_iterator pos);
			const_iterator erase(const_iterator first, const_iterator last);

			void push_back(const T &value);
			void push_back(T &&value);
			void pop_back();
			void push_front(const T &value);
			void push_front(T &&value);
			void pop_front();

			template <typename... Args>
			const_reference emplace_back(Args&&... args);

			template <typename... Args>
			const_reference emplace_front(Args&&... args);

			void resize(size_type count);
			void resize(size_type count, const value_type &value);
		protected:
			using observable_sequence_container<container_type>::mInternal;
			using observable_sequence_container<container_type>::mChanged;
	};

	template <typename T, typename Allocator>
	void observable_list<T, Allocator>::clear() noexcept
	{
		removed_items removedItems;
		mInternal.swap(removedItems);

		mChanged(0, removedItems, {mInternal.begin(), mInternal.end()}, boost::irange<size_type>(0, 0));
	}

	template <typename T, typename Allocator>
	typename observable_list<T, Allocator>::const_iterator observable_list<T, Allocator>::insert(const_iterator pos, const T &value)
	{
		const_iterator addBegin = mInternal.insert(pos, value);

		mChanged(std::distance(mInternal.cbegin(), addBegin), removed_items(), {addBegin, pos}, boost::irange<size_type>(0, 0));
		return addBegin;
	}

	template <typename T, typename Allocator>
	typename observable_list<T, Allocator>::const_iterator observable_list<T, Allocator>::insert(const_iterator pos, T &&value)
	{
		const_iterator addBegin = mInternal.insert(pos, std::move(value));

		mChanged(std::distance(mInternal.cbegin(), addBegin), removed_items(), {addBegin, pos}, boost::irange<size_type>(0, 0));
		return addBegin;
	}

	template <typename T, typename Allocator>
	typename observable_list<T, Allocator>::const_iterator observable_list<T, Allocator>::insert(const_iterator pos, size_type count, const T &value)
	{
		const_iterator addBegin = mInternal.insert(pos, count, value);

		mChanged(std::distance(mInternal.cbegin(), addBegin), removed_items(), {addBegin, pos}, boost::irange<size_type>(0, 0));
		return addBegin;
	}

	template <typename T, typename Allocator>
	typename observable_list<T, Allocator>::const_iterator observable_list<T, Allocator>::insert(const_iterator pos, std::initializer_list<T> ilist)
	{
		const_iterator addBegin = mInternal.insert(pos, ilist);

		mChanged(std::distance(mInternal.cbegin(), addBegin), removed_items(), {addBegin, pos}, boost::irange<size_type>(0, 0));
		return addBegin;
	}

	template <typename T, typename Allocator>
	template <typename InputIt>
	typename observable_list<T, Allocator>::const_iterator observable_list<T, Allocator>::insert(const_iterator pos, InputIt first, InputIt last)
	{
		const const_iterator addBegin = mInternal.insert(pos, first, last);

		mChanged(std::distance(mInternal.cbegin(), addBegin), removed_items(), {addBegin, pos}, boost::irange<size_type>(0, 0));
		return addBegin;
	}

	template <typename T, typename Allocator>
	template <typename... Args>
	typename observable_list<T, Allocator>::const_iterator observable_list<T, Allocator>::emplace(const_iterator pos, Args&&... args)
	{
		const const_iterator addBegin = mInternal.emplace(pos, std::forward<Args>(args)...);

		mChanged(std::distance(mInternal.cbegin(), addBegin), removed_items(), {addBegin, pos}, boost::irange<size_type>(0, 0));
		return addBegin;
	}

	template <typename T, typename Allocator>
	typename observable_list<T, Allocator>::const_iterator observable_list<T, Allocator>::erase(const_iterator pos)
	{
		removed_items removedItems;
		removedItems.push_back(std::move(*pos));
		const auto eraseItr = mInternal.erase(pos);

		mChanged(std::distance(mInternal.begin(), eraseItr), removedItems, {eraseItr, eraseItr}, boost::irange<size_type>(0, 0));
		return eraseItr;
	}

	template <typename T, typename Allocator>
	typename observable_list<T, Allocator>::const_iterator observable_list<T, Allocator>::erase(const_iterator first, const_iterator last)
	{
		removed_items removedItems(first, last);
		const auto eraseItr = mInternal.erase(first, last);

		mChanged(std::distance(mInternal.begin(), eraseItr), removedItems, {eraseItr, eraseItr}, boost::irange<size_type>(0, 0));
		return eraseItr;
	}

	template <typename T, typename Allocator>
	void observable_list<T, Allocator>::push_back(const T &value)
	{
		const auto index = mInternal.size();
		mInternal.push_back(value);

		auto oldEndItr = mInternal.end();
		--oldEndItr;

		mChanged(index, removed_items(), {oldEndItr, mInternal.end()}, boost::irange<size_type>(0, 0));
	}

	template <typename T, typename Allocator>
	void observable_list<T, Allocator>::push_back(T &&value)
	{
		const auto index = mInternal.size();
		mInternal.push_back(std::move(value));

		auto oldEndItr = mInternal.end();
		--oldEndItr;

		mChanged(index, removed_items(), {oldEndItr, mInternal.end()}, boost::irange<size_type>(0, 0));
	}

	template <typename T, typename Allocator>
	void observable_list<T, Allocator>::pop_back()
	{
		removed_items removedItems;
		removedItems.emplace_back(std::move(mInternal.back()));

		mInternal.pop_back();
		const auto index = mInternal.size();

		mChanged(index, removedItems, {mInternal.end(), mInternal.end()}, boost::irange<size_type>(0, 0));
	}

	template <typename T, typename Allocator>
	void observable_list<T, Allocator>::push_front(const T &value)
	{
		const auto oldBeginItr = mInternal.begin();
		mInternal.push_front(value);

		mChanged(0, removed_items(), {mInternal.begin(), oldBeginItr}, boost::irange<size_type>(0, 0));
	}

	template <typename T, typename Allocator>
	void observable_list<T, Allocator>::push_front(T &&value)
	{
		const auto oldBeginItr = mInternal.begin();
		mInternal.push_front(std::move(value));

		mChanged(0, removed_items(), {mInternal.begin(), oldBeginItr}, boost::irange<size_type>(0, 0));
	}

	template <typename T, typename Allocator>
	void observable_list<T, Allocator>::pop_front()
	{
		removed_items removedItems;
		removedItems.emplace_back(std::move(mInternal.front()));

		mInternal.pop_front();

		mChanged(0, removedItems, {mInternal.begin(), mInternal.begin()}, boost::irange<size_type>(0, 0));
	}

	template <typename T, typename Allocator>
	template <typename... Args>
	typename observable_list<T, Allocator>::const_reference observable_list<T, Allocator>::emplace_back(Args&&... args)
	{
		const auto index = mInternal.size();
		const_reference result = mInternal.emplace_back(std::forward<Args>(args)...);

		auto oldEndItr = mInternal.end();
		--oldEndItr;

		mChanged(index, removed_items(), {oldEndItr, mInternal.end()}, boost::irange<size_type>(0, 0));
		return result;
	}

	template <typename T, typename Allocator>
	template <typename... Args>
	typename observable_list<T, Allocator>::const_reference observable_list<T, Allocator>::emplace_front(Args&&... args)
	{
		const auto oldBeginItr = mInternal.begin();
		const_reference result = mInternal.emplace_front(std::forward<Args>(args)...);

		mChanged(0, removed_items(), {mInternal.begin(), oldBeginItr}, boost::irange<size_type>(0, 0));
		return result;
	}

	template <typename T, typename Allocator>
	void observable_list<T, Allocator>::resize(size_type count)
	{
		const auto oldSize = mInternal.size();

		if (oldSize <= count)
		{
			auto oldEndItr = mInternal.end();
			--oldEndItr;
			mInternal.resize(count);
			++oldEndItr;

			mChanged(oldSize, removed_items(), {oldEndItr, mInternal.end()}, boost::irange<size_type>(0, 0));
		}
		else
		{
			auto removedBegin = mInternal.begin();
			std::advance(removedBegin, count);
			removed_items removedItems(removedBegin, mInternal.end());
			mInternal.resize(count);

			mChanged(oldSize, removedItems, {mInternal.end(), mInternal.end()}, boost::irange<size_type>(0, 0));
		}
	}

	template <typename T, typename Allocator>
	void observable_list<T, Allocator>::resize(size_type count, const value_type &value)
	{
		const auto oldSize = mInternal.size();

		if (oldSize <= count)
		{
			auto oldEndItr = mInternal.end();
			--oldEndItr;
			mInternal.resize(count, value);
			++oldEndItr;

			mChanged(oldSize, removed_items(), {oldEndItr, mInternal.end()}, boost::irange<size_type>(0, 0));
		}
		else
		{
			auto removedBegin = mInternal.begin();
			std::advance(removedBegin, count);
			removed_items removedItems(removedBegin, mInternal.end());
			mInternal.resize(count, value);

			mChanged(oldSize, removedItems, {mInternal.end(), mInternal.end()}, boost::irange<size_type>(0, 0));
		}
	}
}

#endif
