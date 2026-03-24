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

#ifndef Kros_Utils_ObservableContainers_observable_unordered_set_hpp
#define Kros_Utils_ObservableContainers_observable_unordered_set_hpp

#include <unordered_set>

#include "observable_associative_container.hpp"

namespace Kros::Utils::ObservableContainers
{
	/*!
		\brief Similar to std::unordered_set, but has a changed event that can be handled.
	*/
	template
	<
		typename Key,
		typename Hash = std::hash<Key>,
		typename KeyEqual = std::equal_to<Key>,
		typename Allocator = std::allocator<Key>
	>
	class observable_unordered_set :
		public observable_associative_container<std::unordered_set<Key, Hash, KeyEqual, Allocator>>
	{
		public:
			using container_type = typename observable_associative_container<std::unordered_set<Key, Hash, KeyEqual, Allocator>>::container_type;
			using key_type = typename observable_associative_container<container_type>::key_type;
			using value_type = typename observable_associative_container<container_type>::value_type;
			using size_type = typename observable_associative_container<container_type>::size_type;
			using const_reference = typename observable_associative_container<container_type>::const_reference;
			using const_iterator = typename observable_associative_container<container_type>::const_iterator;

			using removed_items = typename observable_associative_container<container_type>::removed_items;
			using added_items = typename observable_associative_container<container_type>::added_items;

			inline observable_unordered_set() : observable_associative_container<container_type>() {}
			inline observable_unordered_set(observable_associative_container<container_type> &&obj) : observable_associative_container<container_type>(std::move(obj)) {}
			inline observable_unordered_set(const container_type &container) : observable_associative_container<container_type>(container) {}
			inline observable_unordered_set(container_type &&container) : observable_associative_container<container_type>(std::move(container)) {}
			inline observable_unordered_set(std::initializer_list<value_type> ilist) : observable_associative_container<container_type>(ilist) {}

			template <typename... Args>
			inline observable_unordered_set(Args&&... args) : observable_associative_container<container_type>(std::forward<Args>(args)...) {}

			size_type size() const;

			void clear() noexcept;

			std::pair<const_iterator, bool> insert(const value_type &value);
			std::pair<const_iterator, bool> insert(value_type &&value);
			void insert(std::initializer_list<value_type> ilist);

			template <typename InputIt>
			void insert(InputIt first, InputIt last);

			template <typename... Args>
			std::pair<const_iterator, bool> emplace(Args&&... args);

			const_iterator erase(const_iterator pos);
			const_iterator erase(const_iterator first, const_iterator last);
			size_type erase(const key_type &key);
		protected:
			using observable_associative_container<container_type>::mInternal;
			using observable_associative_container<container_type>::mChanged;
		private:
			size_type capacity() const;
	};

	template <typename Key, typename Hash, typename KeyEqual, typename Allocator>
	typename observable_unordered_set<Key, Hash, KeyEqual, Allocator>::size_type
	observable_unordered_set<Key, Hash, KeyEqual, Allocator>::capacity() const
	{
		return mInternal.max_load_factor()*mInternal.bucket_count();
	}

	template <typename Key, typename Hash, typename KeyEqual, typename Allocator>
	typename observable_unordered_set<Key, Hash, KeyEqual, Allocator>::size_type
	observable_unordered_set<Key, Hash, KeyEqual, Allocator>::size() const
	{
		return observable_associative_container<std::unordered_set<Key, Hash, KeyEqual, Allocator>>::size();
	}

	template <typename Key, typename Hash, typename KeyEqual, typename Allocator>
	void observable_unordered_set<Key, Hash, KeyEqual, Allocator>::clear() noexcept
	{
		removed_items removedItems;
		mInternal.swap(removedItems);

		mChanged(removedItems, mInternal, true);
	}

	template <typename Key, typename Hash, typename KeyEqual, typename Allocator>
	std::pair<typename observable_unordered_set<Key, Hash, KeyEqual, Allocator>::const_iterator, bool>
	observable_unordered_set<Key, Hash, KeyEqual, Allocator>::insert(const value_type &value)
	{
		const auto oldCapacity = capacity();
		const auto result = mInternal.insert(value);

		if (result.second)
		{
			const added_items addedItems = { value };

			mChanged
			(
				removed_items(), addedItems,
				(oldCapacity < size())
			);
		}

		return result;
	}

	template <typename Key, typename Hash, typename KeyEqual, typename Allocator>
	std::pair<typename observable_unordered_set<Key, Hash, KeyEqual, Allocator>::const_iterator, bool>
	observable_unordered_set<Key, Hash, KeyEqual, Allocator>::insert(value_type &&value)
	{
		const auto oldCapacity = capacity();
		const auto result = mInternal.insert(std::move(value));

		if (result.second)
		{
			const added_items addedItems = { *result.first };

			mChanged
			(
				removed_items(), addedItems,
				(oldCapacity < size())
			);
		}

		return result;
	}

	template <typename Key, typename Hash, typename KeyEqual, typename Allocator>
	void observable_unordered_set<Key, Hash, KeyEqual, Allocator>::insert(std::initializer_list<value_type> ilist)
	{
		const auto oldCapacity = capacity();
		added_items addedItems;
		addedItems.reserve(ilist.size());

		for (auto &&item : ilist)
		{
			if (mInternal.count(item) <= 0)
				addedItems.insert(item);
		}

		mInternal.insert(ilist);

		mChanged
		(
			removed_items(), addedItems,
			(oldCapacity < size())
		);
	}

	template <typename Key, typename Hash, typename KeyEqual, typename Allocator>
	template <typename InputIt>
	void observable_unordered_set<Key, Hash, KeyEqual, Allocator>::insert(InputIt first, InputIt last)
	{
		const auto oldCapacity = capacity();
		added_items addedItems;
		addedItems.reserve(std::distance(first, last));

		for (auto itr = first; itr != last; ++itr)
		{
			if (mInternal.count(*itr) <= 0)
				addedItems.insert(*itr);
		}

		mInternal.insert(first, last);

		mChanged
		(
			removed_items(), addedItems,
			(oldCapacity < size())
		);
	}

	template <typename Key, typename Hash, typename KeyEqual, typename Allocator>
	template <typename... Args>
	std::pair<typename observable_unordered_set<Key, Hash, KeyEqual, Allocator>::const_iterator, bool>
	observable_unordered_set<Key, Hash, KeyEqual, Allocator>::emplace(Args&&... args)
	{
		const auto oldCapacity = capacity();
		const auto result = mInternal.emplace(std::forward<Args>(args)...);

		if (result.second)
		{
			const added_items addedItems = { *result.first };

			mChanged
			(
				removed_items(), addedItems,
				(oldCapacity < size())
			);
		}

		return result;
	}

	template <typename Key, typename Hash, typename KeyEqual, typename Allocator>
	typename observable_unordered_set<Key, Hash, KeyEqual, Allocator>::const_iterator
	observable_unordered_set<Key, Hash, KeyEqual, Allocator>::erase(const_iterator pos)
	{
		removed_items removedItems;
		removedItems.reserve(1);
		removedItems.insert(*pos);

		const auto result = mInternal.erase(pos);

		mChanged(removedItems, added_items(), false);
		return result;
	}

	template <typename Key, typename Hash, typename KeyEqual, typename Allocator>
	typename observable_unordered_set<Key, Hash, KeyEqual, Allocator>::const_iterator
	observable_unordered_set<Key, Hash, KeyEqual, Allocator>::erase(const_iterator first, const_iterator last)
	{
		removed_items removedItems(first, last);

		const auto result = mInternal.erase(first, last);

		mChanged(removedItems, added_items(), false);
		return result;
	}

	template <typename Key, typename Hash, typename KeyEqual, typename Allocator>
	typename observable_unordered_set<Key, Hash, KeyEqual, Allocator>::size_type
	observable_unordered_set<Key, Hash, KeyEqual, Allocator>::erase(const key_type &key)
	{
		if (mInternal.count(key) > 0)
		{
			removed_items removedItems;
			removedItems.reserve(1);
			removedItems.insert(key);

			const auto result = mInternal.erase(key);

			mChanged(removedItems, added_items(), false);
			return result;
		}
		else
			return 0;
	}
}

#endif
