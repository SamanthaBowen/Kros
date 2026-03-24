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

#ifndef Kros_Utils_enum_set_hpp
#define Kros_Utils_enum_set_hpp

#include <bitset>
#include <type_traits>

#include "Pointers/fake_ptr.hpp"
#include "Typetraits/enum_traits.hpp"

namespace Kros::Utils
{
	template <typename Key, typename Value>
	class enum_map;

	/*!
		\ingroup Kros_Cpp_Utils
		\brief A collection type similar to set, but optimized for elements of an enum type.

		Internally, enum_set is implemented using a bitset where for each index I, the Ith bit specifies whether the set contains the value (T)I.

		To avoid an exponentially large bitset, the enum type must either have an underlying type of size equal to or smaller than uint8_t's size,
		or it must have a specialized \ref enum_traits.

		Currently, the enum's underlying type must be unsigned.

		\tparam T The element type.
	*/
	template <typename T>
	class enum_set
	{
		static_assert
		(
			std::underlying_type_t<T>(enum_traits<T>::lowest()) >= 0 and
			(
				enum_traits<T>::is_specialized or
				std::underlying_type_t<T>(enum_traits<T>::max()) < 256
			)
		);

		template <typename Key, typename Value>
		friend class Utils::enum_map;

		public:
			using key_type = T;
			using value_type = T;

			// TODO: Use std::underlying_type_t<T> instead of size_t?
			using size_type = size_t;

			using difference_type = ptrdiff_t;
			using reference = T;
			using pointer = fake_ptr<T>;

			class const_iterator;

		private:
			// TODO: Use this in more places in enum_set's code.
			static constexpr size_type index_of(T value)
			{
				return size_type(value);
			}
		public:
			static constexpr size_type max_size()
			{
				return index_of(enum_traits<T>::max()) + 1;
			}

			constexpr enum_set() = default;
			constexpr enum_set(std::initializer_list<value_type> init);

			template <typename Itr>
			constexpr enum_set(Itr &&first, Itr &&last);

			constexpr bool operator ==(const enum_set &rhs) const;
			constexpr bool operator !=(const enum_set &rhs) const;
			constexpr enum_set operator &(const enum_set &rhs) const;
			constexpr enum_set<T> &operator &=(const enum_set &rhs);
			constexpr size_t hash_code() const;

			constexpr const_iterator begin() const;
			constexpr const_iterator cbegin() const;
			constexpr const_iterator end() const;
			constexpr const_iterator cend() const;

			constexpr bool empty() const;
			constexpr size_type size() const;

			constexpr void clear();
			constexpr std::pair<const_iterator, bool> insert(value_type value);
			constexpr size_type erase(key_type key);

			template <typename Iter>
			constexpr void insert(Iter &&begin, Iter &&end);

			constexpr size_type count(key_type key) const;
			constexpr const_iterator find(key_type key) const;
			constexpr bool contains(key_type key) const;
			constexpr std::pair<const_iterator, const_iterator> equal_range(key_type key) const;

			/*!
				\brief Calcuate whether this set is equivalent to or a proper subset of rhs.

				\returns whether this set is equivalent to or a proper subset of rhs.
			*/
			constexpr bool subset_of(enum_set<T> rhs) const;

			/*!
				\brief Calcuate whether this set is equivalent to or a proper superset of rhs.

				\returns whether this set is equivalent to or a proper superset of rhs.
			*/
			constexpr bool superset_of(enum_set<T> rhs) const;
		private:
			std::bitset<max_size()> mFlags;

			constexpr enum_set(std::bitset<max_size()> flags);
	};

	template <typename T>
	class enum_set<T>::const_iterator
	{
		friend enum_set;

		public:
			using value_type = T;
			using difference_type = ptrdiff_t;
			using reference = T;
			using pointer = fake_ptr<T>;
			using iterator_category = std::bidirectional_iterator_tag;

			constexpr bool operator ==(const const_iterator &rhs) const;
			constexpr bool operator !=(const const_iterator &rhs) const;

			constexpr value_type operator *() const;
			constexpr pointer operator ->() const;
			constexpr const_iterator & operator ++();
			constexpr const_iterator operator ++(int);
			constexpr const_iterator & operator --();
			constexpr const_iterator operator --(int);
		private:
			const std::bitset<enum_set<T>::max_size()> *mFlags;
			size_type mIndex;
			
			constexpr const_iterator(const std::bitset<enum_set<T>::max_size()> *flags, size_type index);
	};

	template <typename T>
	inline constexpr enum_set<T>::const_iterator::const_iterator(const std::bitset<enum_set::max_size()> *flags, size_type index) :
		mFlags(flags),
		mIndex(index)
	{
	}

	template <typename T>
	inline constexpr bool enum_set<T>::const_iterator::operator ==(const const_iterator &rhs) const
	{
		return
			mFlags == rhs.mFlags and
			mIndex == rhs.mIndex;
	}

	template <typename T>
	inline constexpr bool enum_set<T>::const_iterator::operator !=(const const_iterator &rhs) const
	{
		return
			mFlags != rhs.mFlags or
			mIndex != rhs.mIndex;
	}

	template <typename T>
	inline constexpr T enum_set<T>::const_iterator::operator *() const
	{
		return T(mIndex);
	}

	template <typename T>
	inline constexpr fake_ptr<T> enum_set<T>::const_iterator::operator ->() const
	{
		return fake_ptr<T>(T(mIndex));
	}

	template <typename T>
	inline constexpr typename enum_set<T>::const_iterator & enum_set<T>::const_iterator::operator ++()
	{
		++mIndex;

		while (mIndex < mFlags->size() and !(*mFlags)[mIndex])
			++mIndex;

		return *this;
	}

	template <typename T>
	inline constexpr typename enum_set<T>::const_iterator enum_set<T>::const_iterator::operator ++(int)
	{
		const auto original = *this;
		++(*this);
		return original;
	}

	template <typename T>
	inline constexpr typename enum_set<T>::const_iterator & enum_set<T>::const_iterator::operator --()
	{
		--mIndex;

		while (0 < mIndex and !(*mFlags)[mIndex])
			--mIndex;

		return *this;
	}

	template <typename T>
	inline constexpr typename enum_set<T>::const_iterator enum_set<T>::const_iterator::operator --(int)
	{
		const auto original = *this;
		--(*this);
		return original;
	}

	template <typename T>
	inline constexpr enum_set<T>::enum_set(std::initializer_list<value_type> init) :
		enum_set(init.begin(), init.end())
	{
	}

	template <typename T>
	template <typename Itr>
	inline constexpr enum_set<T>::enum_set(Itr &&first, Itr &&last)
	{
		for (auto itr = first; itr != last; ++itr)
			mFlags.set(size_type(*itr));
	}

	template <typename T>
	inline constexpr enum_set<T>::enum_set(std::bitset<max_size()> flags) :
		mFlags(flags)
	{
	}

	template <typename T>
	inline constexpr bool enum_set<T>::operator ==(const enum_set &rhs) const
	{
		return mFlags == rhs.mFlags;
	}

	template <typename T>
	inline constexpr bool enum_set<T>::operator !=(const enum_set &rhs) const
	{
		return mFlags != rhs.mFlags;
	}

	template <typename T>
	inline constexpr enum_set<T> enum_set<T>::operator &(const enum_set<T> &rhs) const
	{
		return enum_set<T>(mFlags & rhs.mFlags);
	}

	template <typename T>
	inline constexpr enum_set<T> &enum_set<T>::operator &=(const enum_set<T> &rhs)
	{
		mFlags &= rhs.mFlags;
		return *this;
	}

	template <typename T>
	inline constexpr size_t enum_set<T>::hash_code() const
	{
		return std::hash<decltype(mFlags)>()(mFlags);
	}

	template <typename T>
	inline constexpr typename enum_set<T>::const_iterator enum_set<T>::begin() const
	{
		return cbegin();
	}

	template <typename T>
	inline constexpr typename enum_set<T>::const_iterator enum_set<T>::cbegin() const
	{
		size_t i = 0;

		for (i = 0; i < mFlags.size(); ++i)
		{
			if (mFlags[i])
				break;
		}

		return const_iterator(&mFlags, i);
	}

	template <typename T>
	inline constexpr typename enum_set<T>::const_iterator enum_set<T>::end() const
	{
		return cend();
	}

	template <typename T>
	inline constexpr typename enum_set<T>::const_iterator enum_set<T>::cend() const
	{
		return const_iterator(&mFlags, mFlags.size());
	}

	template <typename T>
	inline constexpr bool enum_set<T>::empty() const
	{
		return mFlags.none();
	}

	template <typename T>
	inline constexpr typename enum_set<T>::size_type enum_set<T>::size() const
	{
		return mFlags.count();
	}

	template <typename T>
	inline constexpr void enum_set<T>::clear()
	{
		mFlags.reset();
	}

	template <typename T>
	inline constexpr std::pair<typename enum_set<T>::const_iterator, bool> enum_set<T>::insert(value_type value)
	{
		const auto notContained = !contains(value);

		mFlags.set(size_type(value));
		return { find(value), notContained };
	}

	template <typename T>
	template <typename Iter>
	inline constexpr void enum_set<T>::insert(Iter &&begin, Iter &&end)
	{
		for (auto itr = begin; itr != end; ++itr)
			mFlags.set(size_type(*itr));
	}

	template <typename T>
	inline constexpr typename enum_set<T>::size_type enum_set<T>::erase(key_type key)
	{
		const auto contained = contains(key);

		mFlags.reset(size_type(key));
		return contained ? 1 : 0;
	}

	template <typename T>
	inline constexpr typename enum_set<T>::size_type enum_set<T>::count(key_type key) const
	{
		return contains(key) ? 1 : 0;
	}

	template <typename T>
	inline constexpr typename enum_set<T>::const_iterator enum_set<T>::find(key_type key) const
	{
		return contains(key) ? const_iterator(&mFlags, size_type(key)) : cend();
	}

	template <typename T>
	inline constexpr bool enum_set<T>::contains(key_type key) const
	{
		return mFlags[size_type(key)];
	}

	template <typename T>
	inline constexpr
	std::pair<typename enum_set<T>::const_iterator, typename enum_set<T>::const_iterator>
	enum_set<T>::equal_range(key_type key) const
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

	template <typename T>
	inline constexpr bool enum_set<T>::subset_of(enum_set<T> rhs) const
	{
		// If this has a flag that rhs doesn't have, this will be false.
		return (mFlags | rhs.mFlags) == rhs.mFlags;
	}

	template <typename T>
	inline constexpr bool enum_set<T>::superset_of(enum_set<T> rhs) const
	{
		// If this doesn't have a flag that rhs does, this will be false.
		return (mFlags & rhs.mFlags) == rhs.mFlags;
	}
}

namespace std
{
	template <typename T>
	struct hash<Kros::Utils::enum_set<T>>
	{
		constexpr size_t operator ()(const Kros::Utils::enum_set<T> & obj)
		{
			return obj.hash_code();
		}
	};
}

#endif
