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

#ifndef Kros_Utils_Threadsafe_threadsafe_unordered_map_hpp
#define Kros_Utils_Threadsafe_threadsafe_unordered_map_hpp

#include <shared_mutex>
#include <unordered_map>

namespace Kros::Utils::Threadsafe
{
	// TODO: Fix: If lock is called by a thread that already owns the mutex in any mode (shared or exclusive), the behavior is undefined.
	// TODO: Implement remaining functions.

	//! \brief Similar to std::unordered_map, but with added thread-safety.
	template <typename Key, typename T, typename Hash = std::hash<Key>, typename KeyEqual = std::equal_to<Key>>
	class threadsafe_unordered_map
	{
		private:
			std::unordered_map<Key, T, Hash, KeyEqual> mInternal;
			mutable std::shared_timed_mutex mMutex;

			using internal_map = decltype(mInternal);
			using internal_mutable_iterator = typename decltype(mInternal)::iterator;
			using internal_const_iterator = typename decltype(mInternal)::const_iterator;
			using shared_lock = typename std::shared_lock<decltype(mMutex)>;
			using unique_lock = typename std::unique_lock<decltype(mMutex)>;
		public:
			using key_type = typename decltype(mInternal)::key_type;
			using mapped_type = typename decltype(mInternal)::mapped_type;
			using value_type = typename decltype(mInternal)::value_type;
			using size_type = typename decltype(mInternal)::size_type;

			using mutable_reference = value_type &;
			using const_reference = const value_type &;

			class const_iterator
			{
				friend class threadsafe_unordered_map;

				private:
					internal_const_iterator mIter;
					shared_lock mLock;

					const_iterator(internal_const_iterator &&iter, shared_lock &&lk) :
						mIter(std::move(iter)),
						mLock(std::move(lk))
					{
					}
				public:
					const_iterator(const const_iterator &other) :
						mIter(other.mIter),
						mLock(*(other.mLock.mutex()))
					{
					}

					bool operator ==(const const_iterator &rhs) const
					{
						return mIter == rhs.mIter;
					}

					bool operator !=(const const_iterator &rhs) const
					{
						return mIter != rhs.mIter;
					}

					const_reference operator *() const
					{
						return *mIter;
					}

					const_iterator &operator ++()
					{
						++mIter;
						return *this;
					}
			};

			class const_view
			{
				friend class threadsafe_unordered_map;

				private:
					const internal_map *mInternal;
					shared_lock mLock;

					const_view(const threadsafe_unordered_map &map) :
						mInternal(&map.mInternal),
						mLock(map.mMutex)
					{
					}
				public:
					const_view(const_view &&other) :
						mInternal(std::exchange(other.mInternal, nullptr)),
						mLock(std::move(other.mLock))
					{
					}

					// TODO: Copy Constructor

					internal_const_iterator cbegin() const
					{
						return mInternal->cbegin();
					}

					internal_const_iterator begin() const
					{
						return cbegin();
					}

					internal_const_iterator cend() const
					{
						return mInternal->cend();
					}

					internal_const_iterator end() const
					{
						return cend();
					}

					bool empty() const
					{
						return mInternal->empty();
					}

					size_t size() const
					{
						return mInternal->size();
					}

					const mapped_type &at(const key_type &key) const
					{
						return mInternal->at(key);
					}

					size_type count(const key_type &key) const
					{
						return mInternal->count(key);
					}
			};

			class mutable_view
			{
				friend class threadsafe_unordered_map;

				private:
					internal_map *mInternal;
					unique_lock mLock;

					mutable_view(threadsafe_unordered_map &map) :
						mInternal(&map.mInternal),
						mLock(map.mMutex)
					{
					}
				public:
					mutable_view(mutable_view &&other) :
						mInternal(std::exchange(other.mInternal, nullptr)),
						mLock(std::move(other.mLock))
					{
					}

					internal_const_iterator cbegin() const
					{
						return mInternal->cbegin();
					}

					internal_mutable_iterator begin()
					{
						return mInternal->begin();
					}

					internal_const_iterator cend() const
					{
						return mInternal->cend();
					}

					internal_mutable_iterator end() const
					{
						return mInternal->end();
					}

					bool empty() const
					{
						return mInternal->empty();
					}

					void clear()
					{
						mInternal->clear();
					}

					template <typename... Args>
					std::pair<internal_mutable_iterator, bool> emplace(Args&&... args)
					{
						return mInternal->emplace(std::forward<Args>(args)...);
					}

					size_type erase(const key_type &key)
					{
						return mInternal->erase(key);
					}

					size_t size() const
					{
						return mInternal->size();
					}

					const mapped_type &at(const key_type &key) const
					{
						return mInternal->at(key);
					}

					mapped_type &at(const key_type &key)
					{
						return mInternal->at(key);
					}

					size_type count(const key_type &key) const
					{
						return mInternal->count(key);
					}
			};

			const_view make_const_view() const
			{
				return const_view(*this);
			}

			mutable_view make_mutable_view()
			{
				return mutable_view(*this);
			}

			const_iterator cbegin() const
			{
				shared_lock lk(mMutex);
				return const_iterator(mInternal.cbegin(), std::move(lk));
			}

			const_iterator begin() const
			{
				return cbegin();
			}

			const_iterator cend() const
			{
				shared_lock lk(mMutex);
				return const_iterator(mInternal.cend(), std::move(lk));
			}

			const_iterator end() const
			{
				return cend();
			}

			bool empty() const
			{
				shared_lock lk(mMutex);
				return mInternal.empty();
			}

			size_t size() const
			{
				shared_lock lk(mMutex);
				return mInternal.size();
			}

			const mapped_type &at(const key_type &key) const
			{
				shared_lock lk(mMutex);
				return mInternal.at(key);
			}

			size_type count(const key_type &key) const
			{
				shared_lock lk(mMutex);
				return mInternal.count(key);
			}
	};
}
}
}

#endif
