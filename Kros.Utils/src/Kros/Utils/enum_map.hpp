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

#ifndef Kros_Utils_enum_map_hpp
#define Kros_Utils_enum_map_hpp

#include <stdexcept>

#include "enum_set.hpp"
#include "Pointers/fake_ptr.hpp"

namespace Kros::Utils
{
	/*!
		\ingroup Kros_Cpp_Utils
		\brief A collection type similar to map, but optimized for keys of an enum type.

		Internally, enum_map is implemented using a vector where for each index I corresponds to an enum value.

		The enum type must either have an underlying type of size equal to or smaller than uint8_t's size,
		or it must have a specialized \ref enum_traits.

		Currently, the enum's underlying type must be unsigned.

		\tparam Key The key type.
		\tparam Value The value type.
	*/
	template <typename Key, typename Value>
	class enum_map
	{
		public:
			using key_type = Key;
			using mapped_type = Value;
			using value_type = std::pair<const key_type, mapped_type>;
			using size_type = typename enum_set<Key>::size_type;
			using difference_type = typename enum_set<Key>::difference_type;

			class const_iterator;

			friend enum_map::const_iterator;

			static constexpr size_type max_size()
			{
				return enum_set<key_type>::max_size();
			}

			constexpr enum_map() = default;
			constexpr enum_map(const enum_map &other);
			constexpr enum_map(enum_map &&other);
			constexpr enum_map(std::initializer_list<value_type> init);

			template <typename Itr>
			constexpr enum_map(Itr &&first, Itr &&last);

			// TODO: Make destructor default and trivial if mapped_type is trivially destructed.
			~enum_map();

			constexpr enum_map &operator =(const enum_map &other);
			constexpr enum_map &operator =(enum_map &&other);

			constexpr bool operator ==(const enum_map &rhs) const;
			constexpr bool operator !=(const enum_map &rhs) const;

			constexpr const mapped_type &operator [](key_type key) const&;
			constexpr mapped_type &operator [](key_type key) &;
			constexpr mapped_type &&operator [](key_type key) &&;

			constexpr const mapped_type &at(key_type key) const&;
			constexpr mapped_type &at(key_type key) &;
			constexpr mapped_type &&at(key_type key) &&;

			constexpr const_iterator begin() const;
			constexpr const_iterator cbegin() const;
			constexpr const_iterator end() const;
			constexpr const_iterator cend() const;

			constexpr bool empty() const;
			constexpr size_type size() const;

			constexpr void clear();
			constexpr size_type erase(key_type key);

			constexpr std::pair<const_iterator, bool> insert(const value_type &value);
			constexpr std::pair<const_iterator, bool> insert(value_type &&value);

			template <typename Iter>
			constexpr void insert(Iter &&begin, Iter &&end);

			template <typename... Args>
			constexpr std::pair<const_iterator, bool> emplace(Args &&... args);

			constexpr size_type count(key_type key) const;
			constexpr const_iterator find(key_type key) const;
			constexpr bool contains(key_type key) const;
			constexpr std::pair<const_iterator, const_iterator> equal_range(key_type key) const;
		private:
			enum_set<key_type> mKeys;
			std::array<std::aligned_union_t<0, mapped_type>, max_size()> mValues;

			constexpr const mapped_type &unchecked_at(key_type key) const&;
			constexpr mapped_type &unchecked_at(key_type key) &;
			constexpr mapped_type &&unchecked_at(key_type key) &&;
	};

	template <typename Key, typename Value>
	class enum_map<Key, Value>::const_iterator
	{
		friend enum_map;

		public:
			using value_type = std::pair<const key_type, const mapped_type &>;
			using reference = value_type;
			using pointer = Utils::fake_ptr<value_type>;
			using iterator_category = std::bidirectional_iterator_tag;

			constexpr bool operator ==(const const_iterator &rhs) const;
			constexpr bool operator !=(const const_iterator &rhs) const;

			constexpr reference operator *() const;
			constexpr pointer operator ->() const;
			constexpr const_iterator & operator ++();
			constexpr const_iterator operator ++(int);
			constexpr const_iterator & operator --();
			constexpr const_iterator operator --(int);
		private:
			using key_iterator = typename decltype(std::declval<enum_map>().mKeys)::const_iterator;
			using value_iterator = typename decltype(std::declval<enum_map>().mValues)::const_iterator;

			key_iterator mKeyIter;
			value_iterator mValueIter;
			
			constexpr const_iterator(key_iterator keyIter, value_iterator valueIter);
	};

	template <typename Key, typename Value>
	inline constexpr enum_map<Key, Value>::const_iterator::const_iterator
	(
		key_iterator keyIter, value_iterator valueIter
	) :
		mKeyIter(std::move(keyIter)),
		mValueIter(std::move(valueIter))
	{
	}

	template <typename Key, typename Value>
	inline constexpr bool enum_map<Key, Value>::const_iterator::operator ==(const const_iterator &rhs) const
	{
		return mValueIter == rhs.mValueIter;
	}

	template <typename Key, typename Value>
	inline constexpr bool enum_map<Key, Value>::const_iterator::operator !=(const const_iterator &rhs) const
	{
		return mValueIter != rhs.mValueIter;
	}

	template <typename Key, typename Value>
	inline constexpr typename enum_map<Key, Value>::const_iterator::reference enum_map<Key, Value>::const_iterator::operator *() const
	{
		return { *mKeyIter, *(const mapped_type *)(mValueIter) };
	}

	template <typename Key, typename Value>
	inline constexpr typename enum_map<Key, Value>::const_iterator::pointer enum_map<Key, Value>::const_iterator::operator ->() const
	{
		return fake_ptr<value_type>(**this);
	}

	template <typename Key, typename Value>
	inline constexpr typename enum_map<Key, Value>::const_iterator & enum_map<Key, Value>::const_iterator::operator ++()
	{
		size_type oldIndex = enum_set<Key>::index_of(*mKeyIter);
		size_type newIndex = enum_set<Key>::index_of(*(++mKeyIter));

		mValueIter += (newIndex - oldIndex);

		return *this;
	}

	template <typename Key, typename Value>
	inline constexpr typename enum_map<Key, Value>::const_iterator enum_map<Key, Value>::const_iterator::operator ++(int)
	{
		const auto original = *this;
		++(*this);
		return original;
	}

	template <typename Key, typename Value>
	inline constexpr typename enum_map<Key, Value>::const_iterator & enum_map<Key, Value>::const_iterator::operator --()
	{
		size_type oldIndex = enum_set<Key>::index_of(*mKeyIter);
		size_type newIndex = enum_set<Key>::index_of(*(--mKeyIter));

		mValueIter += (newIndex - oldIndex);

		return *this;
	}

	template <typename Key, typename Value>
	inline constexpr typename enum_map<Key, Value>::const_iterator enum_map<Key, Value>::const_iterator::operator --(int)
	{
		const auto original = *this;
		--(*this);
		return original;
	}

	template <typename Key, typename Value>
	constexpr enum_map<Key, Value>::enum_map(const enum_map &other) :
		mKeys(other.mKeys)
	{
		for (const auto key : mKeys)
			new (&unchecked_at(key)) mapped_type(other.unchecked_at(key));
	}

	template <typename Key, typename Value>
	constexpr enum_map<Key, Value>::enum_map(enum_map &&other) :
		mKeys(other.mKeys)
	{
		for (const auto key : mKeys)
			new (&unchecked_at(key)) mapped_type(std::move(other.unchecked_at(key)));
	}

	template <typename Key, typename Value>
	inline constexpr enum_map<Key, Value>::enum_map(std::initializer_list<value_type> init) :
		enum_map(init.begin(), init.end())
	{
	}

	template <typename Key, typename Value>
	template <typename Itr>
	inline constexpr enum_map<Key, Value>::enum_map(Itr &&first, Itr &&last)
	{
		insert(std::forward<Itr>(first), std::forward<Itr>(last));
	}

	template <typename Key, typename Value>
	inline enum_map<Key, Value>::~enum_map()
	{
		for (const auto key : mKeys)
			unchecked_at(key).~mapped_type();
	}

	template <typename Key, typename Value>
	constexpr enum_map<Key, Value> &enum_map<Key, Value>::operator =(const enum_map &rhs)
	{
		clear();

		mKeys = rhs.mKeys;

		for (const auto key : mKeys)
			new (&unchecked_at(key)) mapped_type(rhs.unchecked_at(key));

		return *this;
	}

	template <typename Key, typename Value>
	constexpr enum_map<Key, Value> &enum_map<Key, Value>::operator =(enum_map &&rhs)
	{
		clear();

		mKeys = rhs.mKeys;

		for (const auto key : mKeys)
			new (&unchecked_at(key)) mapped_type(std::move(rhs.unchecked_at(key)));

		return *this;
	}

	template <typename Key, typename Value>
	inline constexpr bool enum_map<Key, Value>::operator ==(const enum_map &rhs) const
	{
		if (mKeys != rhs.mKeys)
			return false;
		else
		{
			for (const auto key : mKeys)
			{
				if (unchecked_at(key) != rhs.unchecked_at(key))
					return false;
			}

			return true;
		}
	}

	template <typename Key, typename Value>
	inline constexpr bool enum_map<Key, Value>::operator !=(const enum_map &rhs) const
	{
		return !(*this == rhs);
	}

	template <typename Key, typename Value>
	inline constexpr const Value &enum_map<Key, Value>::operator [](key_type key) const&
	{
		return at(key);
	}

	template <typename Key, typename Value>
	inline constexpr Value &enum_map<Key, Value>::operator [](key_type key) &
	{
		if (contains(key))
			return unchecked_at(key);
		else
		{
			mKeys.insert(key);

			auto &value = unchecked_at(key);
			new (&value) mapped_type();
			return value;
		}
	}

	template <typename Key, typename Value>
	inline constexpr Value &&enum_map<Key, Value>::operator [](key_type key) &&
	{
		return std::move((*this)[key]);
	}

	template <typename Key, typename Value>
	inline constexpr const Value &enum_map<Key, Value>::unchecked_at(key_type key) const&
	{
		return *(const mapped_type *)(&mValues[enum_set<key_type>::index_of(key)]);
	}

	template <typename Key, typename Value>
	inline constexpr Value &enum_map<Key, Value>::unchecked_at(key_type key) &
	{
		return *(mapped_type *)(&mValues[enum_set<key_type>::index_of(key)]);
	}

	template <typename Key, typename Value>
	inline constexpr Value &&enum_map<Key, Value>::unchecked_at(key_type key) &&
	{
		return std::move(*(mapped_type *)(&mValues[enum_set<key_type>::index_of(key)]));
	}

	template <typename Key, typename Value>
	inline constexpr const typename enum_map<Key, Value>::mapped_type &enum_map<Key, Value>::at(key_type key) const&
	{
		if (contains(key))
			return unchecked_at(key);
		else
			throw std::out_of_range("enum_map does not contain key.");
	}

	template <typename Key, typename Value>
	inline constexpr typename enum_map<Key, Value>::mapped_type &enum_map<Key, Value>::at(key_type key) &
	{
		if (contains(key))
			return unchecked_at(key);
		else
			throw std::out_of_range("enum_map does not contain key.");
	}

	template <typename Key, typename Value>
	inline constexpr typename enum_map<Key, Value>::mapped_type &&enum_map<Key, Value>::at(key_type key) &&
	{
		if (contains(key))
			return std::move(*this).unchecked_at(key);
		else
			throw std::out_of_range("enum_map does not contain key.");
	}

	template <typename Key, typename Value>
	inline constexpr typename enum_map<Key, Value>::const_iterator enum_map<Key, Value>::begin() const
	{
		return cbegin();
	}

	template <typename Key, typename Value>
	inline constexpr typename enum_map<Key, Value>::const_iterator enum_map<Key, Value>::cbegin() const
	{
		auto keyIter = mKeys.cbegin();
		
		if (keyIter != mKeys.cend())
			return find(*keyIter);
		else
			return cend();
	}

	template <typename Key, typename Value>
	inline constexpr typename enum_map<Key, Value>::const_iterator enum_map<Key, Value>::end() const
	{
		return cend();
	}

	template <typename Key, typename Value>
	inline constexpr typename enum_map<Key, Value>::const_iterator enum_map<Key, Value>::cend() const
	{
		return const_iterator(mKeys.cend(), mValues.cend());
	}

	template <typename Key, typename Value>
	inline constexpr bool enum_map<Key, Value>::empty() const
	{
		return mKeys.empty();
	}

	template <typename Key, typename Value>
	inline constexpr typename enum_map<Key, Value>::size_type enum_map<Key, Value>::size() const
	{
		return mKeys.size();
	}

	template <typename Key, typename Value>
	inline constexpr void enum_map<Key, Value>::clear()
	{
		const auto oldKeys = mKeys;

		for (const auto key : oldKeys)
			erase(key);
	}

	template <typename Key, typename Value>
	inline constexpr std::pair<typename enum_map<Key, Value>::const_iterator, bool> enum_map<Key, Value>::insert(const value_type &value)
	{
		const auto notContained = mKeys.insert(value.first).second;
		
		auto iter = find(value.first);

		if (notContained)
			new (&unchecked_at(value.first)) mapped_type(value.second);

		return { std::move(iter), notContained };
	}

	template <typename Key, typename Value>
	inline constexpr std::pair<typename enum_map<Key, Value>::const_iterator, bool> enum_map<Key, Value>::insert(value_type &&value)
	{
		const auto notContained = mKeys.insert(value.first).second;
		
		auto iter = find(value.first);

		if (notContained)
			new (&unchecked_at(value.first)) mapped_type(std::move(value.second));

		return { std::move(iter), notContained };
	}

	template <typename Key, typename Value>
	template <typename Iter>
	inline constexpr void enum_map<Key, Value>::insert(Iter &&begin, Iter &&end)
	{
		for (auto itr = begin; itr != end; ++itr)
			insert(*itr);
	}

	template <typename Key, typename Value>
	template <typename... Args>
	constexpr std::pair<typename enum_map<Key, Value>::const_iterator, bool> enum_map<Key, Value>::emplace(Args &&... args)
	{
		return insert(value_type(std::forward<Args>(args)...));
	}

	template <typename Key, typename Value>
	inline constexpr typename enum_map<Key, Value>::size_type enum_map<Key, Value>::erase(key_type key)
	{
		const auto erasedCount = mKeys.erase(key);

		if (erasedCount)
			unchecked_at(key).~mapped_type();

		return erasedCount;
	}

	template <typename Key, typename Value>
	inline constexpr typename enum_map<Key, Value>::size_type enum_map<Key, Value>::count(key_type key) const
	{
		return mKeys.count(key);
	}

	template <typename Key, typename Value>
	inline constexpr typename enum_map<Key, Value>::const_iterator enum_map<Key, Value>::find(key_type key) const
	{
		return contains(key) ? const_iterator(mKeys.find(key), &mValues[enum_set<Key>::index_of(key)]) : cend();
	}

	template <typename Key, typename Value>
	inline constexpr bool enum_map<Key, Value>::contains(key_type key) const
	{
		return mKeys.contains(key);
	}

	template <typename Key, typename Value>
	inline constexpr
	std::pair<typename enum_map<Key, Value>::const_iterator, typename enum_map<Key, Value>::const_iterator>
	enum_map<Key, Value>::equal_range(key_type key) const
	{
		const auto begin = find(key);

		if (begin != end())
		{
			auto end = begin;

			return { begin, ++end };
		}
		else
			return { begin, begin };
	}
}

#endif
