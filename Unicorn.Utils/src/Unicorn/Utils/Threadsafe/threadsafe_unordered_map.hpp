#ifndef Unicorn_Utils_Threadsafe_threadsafe_unordered_map_hpp
#define Unicorn_Utils_Threadsafe_threadsafe_unordered_map_hpp

#include <shared_mutex>
#include <unordered_map>

namespace Unicorn
{
namespace Utils
{
namespace Threadsafe
{
	// TODO: Fix: If lock is called by a thread that already owns the mutex in any mode (shared or exclusive), the behavior is undefined.
	// TODO: Implement remaining functions.

	template <typename Key, typename T, typename Hash = std::hash<Key>, typename KeyEqual = std::equal_to<Key>>
	class threadsafe_unordered_map
	{
		private:
			std::unordered_map<Key, T, Hash, KeyEqual> mInternal;
			mutable std::shared_timed_mutex mMutex;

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

			class mutable_iterator
			{
				friend class threadsafe_unordered_map;

				private:
					internal_mutable_iterator mIter;
					unique_lock mLock;

					mutable_iterator(internal_mutable_iterator &&iter, unique_lock &&lk) :
						mIter(std::move(iter)),
						mLock(std::move(lk))
					{
					}
				public:
					mutable_iterator(const mutable_iterator &other) :
						mIter(other.mIter),
						mLock(*(other.mLock.mutex()))
					{
					}

					bool operator ==(const mutable_iterator &rhs) const
					{
						return mIter == rhs.mIter;
					}

					bool operator !=(const mutable_iterator &rhs) const
					{
						return mIter != rhs.mIter;
					}

					mutable_reference operator *() const
					{
						return *mIter;
					}

					mutable_iterator &operator ++()
					{
						++mIter;
						return *this;
					}
			};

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

			// TODO: mbegin

			const_iterator cbegin() const
			{
				shared_lock lk(mMutex);
				return const_iterator(mInternal.cbegin(), std::move(lk));
			}

			const_iterator begin() const
			{
				return cbegin();
			}

			// TODO: mend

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

			void clear()
			{
				unique_lock lk(mMutex);
				mInternal.clear();
			}

			template <typename... Args>
			std::pair<const_iterator, bool> emplace(Args&&... args)
			{
				unique_lock lk(mMutex);
				auto pair = mInternal.emplace(std::forward<Args>(args)...);
				return {const_iterator(pair.first, mMutex), pair.second};
			}

			size_type erase(const key_type &key)
			{
				unique_lock lk(mMutex);
				return mInternal.erase(key);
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
