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

#ifndef Kros_Utils_ObservableContainers_observable_vector_hpp
#define Kros_Utils_ObservableContainers_observable_vector_hpp

#include <vector>

#include "observable_sequence_container.hpp"

namespace Kros::Utils::ObservableContainers
{
	/*!
		\brief Similar to std::vector, but has a changed event that can be handled.
	*/
	template <typename T, typename Allocator = std::allocator<T>>
	class observable_vector :
		public observable_sequence_container<std::vector<T, Allocator>>
	{
		public:
			using container_type = typename observable_sequence_container<std::vector<T, Allocator>>::container_type;
			using value_type = typename observable_sequence_container<container_type>::value_type;
			using size_type = typename observable_sequence_container<container_type>::size_type;
			using const_reference = typename observable_sequence_container<container_type>::const_reference;
			using const_iterator = typename observable_sequence_container<container_type>::const_iterator;
			using const_reverse_iterator = typename observable_sequence_container<container_type>::const_reverse_iterator;

			using removed_items = typename observable_sequence_container<container_type>::removed_items;
			using added_items = typename observable_sequence_container<container_type>::added_items;

			inline observable_vector() : observable_sequence_container<container_type>() {}
			inline observable_vector(observable_sequence_container<container_type> &&obj) : observable_sequence_container<container_type>(std::move(obj)) {}
			inline observable_vector(const container_type &container) : observable_sequence_container<container_type>(container) {}
			inline observable_vector(container_type &&container) : observable_sequence_container<container_type>(std::move(container)) {}
			inline observable_vector(std::initializer_list<value_type> ilist) : observable_sequence_container<container_type>(ilist) {}

			template <typename... Args>
			inline observable_vector(Args&&... args) : observable_sequence_container<container_type>(std::forward<Args>(args)...) {}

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

			template <typename... Args>
			const_reference emplace_back(Args&&... args);

			void resize(size_type count);
			void resize(size_type count, const value_type &value);

			using observable_sequence_container<container_type>::size;
			using observable_sequence_container<container_type>::capacity;
		protected:
			using observable_sequence_container<container_type>::mInternal;
			using observable_sequence_container<container_type>::mChanged;
	};

	template <typename T, typename Allocator>
	void observable_vector<T, Allocator>::clear() noexcept
	{
		removed_items removedItems;
		mInternal.swap(removedItems);

		mChanged
		(
			0, removedItems,
			{mInternal.begin(), mInternal.end()},
			boost::irange<size_type>(0, 0)
		);
	}

	template <typename T, typename Allocator>
	typename observable_vector<T, Allocator>::const_iterator observable_vector<T, Allocator>::insert(const_iterator pos, const T &value)
	{
		const auto oldCapacity = capacity();
		auto addBegin = mInternal.insert(pos, value);
		const auto index = std::distance(mInternal.begin(), addBegin);

		mChanged
		(
			index,
			removed_items(), {addBegin, addBegin + 1},
			(oldCapacity == capacity()) ?
				boost::irange(index, size()) :
				boost::irange(0, size())
		);
		return addBegin;
	}

	template <typename T, typename Allocator>
	typename observable_vector<T, Allocator>::const_iterator observable_vector<T, Allocator>::insert(const_iterator pos, T &&value)
	{
		const auto oldCapacity = capacity();
		auto addBegin = mInternal.insert(pos, std::move(value));
		const size_type index = std::distance(mInternal.begin(), addBegin);

		mChanged
		(
			index,
			removed_items(), {addBegin, addBegin + 1},
			(oldCapacity == capacity()) ?
				boost::irange(index, size()) :
				boost::irange<size_type>(0, size())
		);
		return addBegin;
	}

	template <typename T, typename Allocator>
	typename observable_vector<T, Allocator>::const_iterator observable_vector<T, Allocator>::insert(const_iterator pos, size_type count, const T &value)
	{
		const auto oldCapacity = capacity();
		auto addBegin = mInternal.insert(pos, count, value);
		const size_type index = std::distance(mInternal.begin(), addBegin);

		mChanged
		(
			index,
			removed_items(), {addBegin, addBegin + count},
			(oldCapacity == capacity()) ?
				boost::irange(index, size()) :
				boost::irange(0, size())
		);
		return addBegin;
	}

	template <typename T, typename Allocator>
	typename observable_vector<T, Allocator>::const_iterator observable_vector<T, Allocator>::insert(const_iterator pos, std::initializer_list<T> ilist)
	{
		const auto oldCapacity = capacity();
		auto addBegin = mInternal.insert(pos, ilist);
		const size_type index = std::distance(mInternal.begin(), addBegin);

		mChanged
		(
			index,
			removed_items(), {addBegin, addBegin + ilist.count},
			(oldCapacity == capacity()) ?
				boost::irange(index, size()) :
				boost::irange(0, size())
		);
		return addBegin;
	}

	template <typename T, typename Allocator>
	template <typename InputIt>
	typename observable_vector<T, Allocator>::const_iterator observable_vector<T, Allocator>::insert(const_iterator pos, InputIt first, InputIt last)
	{
		const auto oldCapacity = capacity();
		const auto distance = std::distance(first, last);
		const auto addBegin = mInternal.insert(pos, first, last);
		const size_type index = std::distance(mInternal.begin(), addBegin);

		mChanged
		(
			index,
			removed_items(), {addBegin, addBegin + distance},
			(oldCapacity == capacity()) ?
				boost::irange(index, size()) :
				boost::irange(0, size())
		);
		return addBegin;
	}

	template <typename T, typename Allocator>
	template <typename... Args>
	typename observable_vector<T, Allocator>::const_iterator observable_vector<T, Allocator>::emplace(const_iterator pos, Args&&... args)
	{
		const auto oldCapacity = capacity();
		const auto addBegin = mInternal.emplace(pos, std::forward<Args>(args)...);
		const size_type index = std::distance(mInternal.begin(), addBegin);

		mChanged
		(
			index,
			removed_items(), {addBegin, addBegin + 1},
			(oldCapacity == capacity()) ?
				boost::irange(index, size()) :
				boost::irange<size_type>(0, size())
		);
		return addBegin;
	}

	template <typename T, typename Allocator>
	typename observable_vector<T, Allocator>::const_iterator observable_vector<T, Allocator>::erase(const_iterator pos)
	{
		removed_items removedItems;
		removedItems.reserve(1);
		removedItems.emplace_back(std::move(*pos));
		const auto eraseItr = mInternal.erase(pos);
		const size_type index = std::distance(mInternal.begin(), eraseItr);

		mChanged
		(
			index,
			removedItems, {eraseItr, eraseItr},
			boost::irange(index, size())
		);
		return eraseItr;
	}

	template <typename T, typename Allocator>
	typename observable_vector<T, Allocator>::const_iterator observable_vector<T, Allocator>::erase(const_iterator first, const_iterator last)
	{
		removed_items removedItems(first, last);
		const auto eraseItr = mInternal.erase(first, last);
		const size_type index = std::distance(mInternal.begin(), eraseItr);

		mChanged
		(
			index,
			removedItems, {eraseItr, eraseItr},
			boost::irange(index, size())
		);
		return eraseItr;
	}

	template <typename T, typename Allocator>
	void observable_vector<T, Allocator>::push_back(const T &value)
	{
		const auto oldCapacity = mInternal.capacity();
		const size_type index = mInternal.size();
		mInternal.push_back(value);

		mChanged
		(
			index,
			removed_items(), {mInternal.begin() + index, mInternal.end()},
			(oldCapacity == mInternal.capacity()) ?
				boost::irange(index, index) :
				boost::irange<size_type>(0, mInternal.size())
		);
	}

	template <typename T, typename Allocator>
	void observable_vector<T, Allocator>::push_back(T &&value)
	{
		const auto oldCapacity = mInternal.capacity();
		const size_type index = mInternal.size();
		mInternal.push_back(std::move(value));

		mChanged
		(
			index,
			removed_items(), {mInternal.begin() + index, mInternal.end()},
			(oldCapacity == mInternal.capacity()) ?
				boost::irange(index, index) :
				boost::irange<size_type>(0, mInternal.size())
		);
	}

	template <typename T, typename Allocator>
	void observable_vector<T, Allocator>::pop_back()
	{
		removed_items removedItems;
		removedItems.reserve(1);
		removedItems.emplace_back(std::move(mInternal.back()));
		mInternal.pop_back();
		const size_type index = mInternal.size();

		mChanged
		(
			index,
			removedItems, {mInternal.end(), mInternal.end()},
			boost::irange(index, index)
		);
	}

	template <typename T, typename Allocator>
	template <typename... Args>
	typename observable_vector<T, Allocator>::const_reference observable_vector<T, Allocator>::emplace_back(Args&&... args)
	{
		const auto oldCapacity = mInternal.capacity();
		const size_type index = mInternal.size();
		const_reference result = mInternal.emplace_back(std::forward<Args>(args)...);

		mChanged
		(
			index,
			removed_items(), {mInternal.begin() + index, mInternal.end()},
			(oldCapacity == mInternal.capacity()) ?
				boost::irange(index, index) :
				boost::irange<size_type>(0, mInternal.size())
		);
		return result;
	}

	template <typename T, typename Allocator>
	void observable_vector<T, Allocator>::resize(size_type count)
	{
		const auto oldSize = mInternal.size();

		if (oldSize < count)
		{
			const auto oldCapacity = mInternal.capacity();
			mInternal.resize(count);

			mChanged
			(
				oldSize,
				removed_items(), {mInternal.begin() + oldSize, mInternal.end()},
				(oldCapacity == mInternal.capacity()) ?
					boost::irange<size_type>(oldSize, oldSize) :
					boost::irange<size_type>(0, mInternal.size())
			);
		}
		else if (count < oldSize)
		{
			removed_items removedItems(mInternal.begin() + count, mInternal.end());
			mInternal.resize(count);

			mChanged
			(
				oldSize,
				removedItems, {mInternal.end(), mInternal.end()},
				boost::irange<size_type>(count, count)
			);
		}
	}

	template <typename T, typename Allocator>
	void observable_vector<T, Allocator>::resize(size_type count, const value_type &value)
	{
		const auto oldSize = mInternal.size();

		if (oldSize < count)
		{
			const auto oldCapacity = mInternal.capacity();
			mInternal.resize(count, value);

			mChanged
			(
				oldSize,
				removed_items(), {mInternal.begin() + oldSize, mInternal.end()},
				(oldCapacity == mInternal.capacity()) ?
					boost::irange<size_type>(oldSize, oldSize) :
					boost::irange<size_type>(0, mInternal.size())
			);
		}
		else if (count < oldSize)
		{
			removed_items removedItems(mInternal.begin() + count, mInternal.end());
			mInternal.resize(count, value);

			mChanged
			(
				oldSize,
				removedItems, {mInternal.end(), mInternal.end()},
				boost::irange<size_type>(count, count)
			);
		}
	}
}

#endif
