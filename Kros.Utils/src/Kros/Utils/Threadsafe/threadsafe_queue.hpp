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

#ifndef Kros_Utils_Threadsafe_threadsafe_queue_hpp
#define Kros_Utils_Threadsafe_threadsafe_queue_hpp

#include <mutex>
#include <queue>
#include <shared_mutex>
#include <utility>

namespace Kros::Utils::Threadsafe
{
	// TODO: Implement remaining functions.

	/*!
		\brief Similar to std::queue, but with added thread-safety.
	*/
	template <typename T, typename Container = std::deque<T>>
	class threadsafe_queue
	{
		private:
			std::queue<T, Container> mInternal;
			mutable std::shared_mutex mMutex;

			using internal_queue = decltype(mInternal);
			using shared_lock = typename std::shared_lock<decltype(mMutex)>;
			using unique_lock = typename std::unique_lock<decltype(mMutex)>;
		public:
			using value_type = typename decltype(mInternal)::value_type;
			using size_type = typename decltype(mInternal)::size_type;

			using mutable_reference = value_type &;
			using const_reference = const value_type &;

			class const_view
			{
				friend class Threadsafe::threadsafe_queue<T, Container>;

				private:
					const internal_queue *mInternal;
					shared_lock mLock;

					const_view(const threadsafe_queue &queue) :
						mInternal(&queue.mInternal),
						mLock(queue.mMutex)
					{
					}
				public:
					const_view(const const_view &other) :
						mInternal(other.mInternal),
						mLock(*other.mLock.mutex())
					{
					}

					const_view(const_view &&other) :
						mInternal(std::exchange(other.mInternal, nullptr)),
						mLock(std::move(other.mLock))
					{
					}

					bool empty() const;
					size_type size() const;
					const value_type &front() const;
					const value_type &back() const;
					size_type count(const value_type &value) const;
			};

			class mutable_view
			{
				friend class Threadsafe::threadsafe_queue<T, Container>;

				private:
					internal_queue *mInternal;
					unique_lock mLock;

					mutable_view(threadsafe_queue &queue) :
						mInternal(&queue.mInternal),
						mLock(queue.mMutex)
					{
					}
				public:
					mutable_view(mutable_view &&other) :
						mInternal(std::exchange(other.mInternal, nullptr)),
						mLock(std::move(other.mLock))
					{
					}

					void swap(std::queue<T, Container> &other);

					bool empty() const;
					void clear();
					size_t size() const;
					const value_type &front() const;
					const value_type &back() const;
					value_type &front();
					value_type &back();

					size_type count(const value_type &value) const
					{
						return mInternal->count(value);
					}

					void push(value_type &&value)
					{
						mInternal->push(std::move(value));
					}

					template <typename... Args>
					decltype(auto) emplace(Args&&... args)
					{
						return mInternal->emplace(std::forward<Args>(args)...);
					}

					void pop()
					{
						mInternal->pop();
					}

					bool pop(value_type &out)
					{
						if (mInternal->empty())
							return false;
						else
						{
							out = move(mInternal->front());
							mInternal->pop();
							return true;
						}
					}
			};

			void swap(std::queue<T, Container> &other);

			const_view make_const_view() const;
			mutable_view make_mutable_view();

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

			const value_type &front() const
			{
				shared_lock lk(mMutex);
				return mInternal.front();
			}

			const value_type &back() const
			{
				shared_lock lk(mMutex);
				return mInternal.back();
			}

			size_type count(const value_type &value) const
			{
				shared_lock lk(mMutex);
				return mInternal.count(value);
			}

			void push(value_type &&value)
			{
				unique_lock lk(mMutex);
				mInternal.push(std::move(value));
			}

			template <typename... Args>
			decltype(auto) emplace(Args&&... args)
			{
				unique_lock lk(mMutex);
				return mInternal.emplace(std::forward<Args>(args)...);
			}

			void pop()
			{
				unique_lock lk(mMutex);
				mInternal.pop();
			}

			bool pop(value_type &out)
			{
				unique_lock lk(mMutex);

				if (mInternal.empty())
					return false;
				else
				{
					out = move(mInternal.front());
					mInternal.pop();
					return true;
				}
			}
	};

	template <typename T, typename Container>
	inline bool threadsafe_queue<T, Container>::const_view::empty() const
	{
		return mInternal->empty();
	}

	template <typename T, typename Container>
	inline
	typename threadsafe_queue<T, Container>::size_type
	threadsafe_queue<T, Container>::const_view::size() const
	{
		return mInternal->size();
	}

	template <typename T, typename Container>
	inline
	const typename threadsafe_queue<T, Container>::value_type &
	threadsafe_queue<T, Container>::const_view::front() const
	{
		return mInternal->front();
	}

	template <typename T, typename Container>
	inline
	const typename threadsafe_queue<T, Container>::value_type &
	threadsafe_queue<T, Container>::const_view::back() const
	{
		return mInternal->back();
	}

	template <typename T, typename Container>
	inline
	typename threadsafe_queue<T, Container>::size_type
	threadsafe_queue<T, Container>::const_view::count(const value_type &value) const
	{
		return mInternal->count(value);
	}

	template <typename T, typename Container>
	inline void threadsafe_queue<T, Container>::mutable_view::swap(std::queue<T, Container> &other)
	{
		return mInternal->swap(other);
	}

	template <typename T, typename Container>
	inline bool threadsafe_queue<T, Container>::mutable_view::empty() const
	{
		return mInternal->empty();
	}

	template <typename T, typename Container>
	inline void threadsafe_queue<T, Container>::mutable_view::clear()
	{
		mInternal->clear();
	}

	template <typename T, typename Container>
	inline size_t threadsafe_queue<T, Container>::mutable_view::size() const
	{
		return mInternal->size();
	}

	template <typename T, typename Container>
	inline
	const typename threadsafe_queue<T, Container>::value_type &
	threadsafe_queue<T, Container>::mutable_view::front() const
	{
		return mInternal->front();
	}

	template <typename T, typename Container>
	inline
	const typename threadsafe_queue<T, Container>::value_type &
	threadsafe_queue<T, Container>::mutable_view::back() const
	{
		return mInternal->back();
	}

	template <typename T, typename Container>
	inline
	typename threadsafe_queue<T, Container>::value_type &
	threadsafe_queue<T, Container>::mutable_view::front()
	{
		return mInternal->front();
	}

	template <typename T, typename Container>
	inline
	typename threadsafe_queue<T, Container>::value_type &
	threadsafe_queue<T, Container>::mutable_view::back()
	{
		return mInternal->back();
	}

	template <typename T, typename Container>
	inline void threadsafe_queue<T, Container>::swap(std::queue<T, Container> &other)
	{
		make_mutable_view().swap(other);
	}

	template <typename T, typename Container>
	inline typename threadsafe_queue<T, Container>::const_view threadsafe_queue<T, Container>::make_const_view() const
	{
		return const_view(*this);
	}

	template <typename T, typename Container>
	inline typename threadsafe_queue<T, Container>::mutable_view threadsafe_queue<T, Container>::make_mutable_view()
	{
		return mutable_view(*this);
	}
}

#endif
