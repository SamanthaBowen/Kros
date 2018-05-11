#ifndef Unicorn_Utils_Threadsafe_threadsafe_queue_hpp
#define Unicorn_Utils_Threadsafe_threadsafe_queue_hpp

#include <shared_mutex>
#include <queue>

namespace Unicorn
{
namespace Utils
{
namespace Threadsafe
{
	// TODO: Implement remaining functions.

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
						mLock(other.mLock.mutex()->lock_shared())
					{
					}

					const_view(const_view &&other) :
						mInternal(std::exchange(other.mInternal, nullptr)),
						mLock(std::move(other.mLock))
					{
					}

					bool empty() const
					{
						return mInternal->empty();
					}

					size_t size() const
					{
						return mInternal->size();
					}

					const value_type &front() const
					{
						return mInternal->front();
					}

					const value_type &back() const
					{
						return mInternal->back();
					}

					size_type count(const value_type &value) const
					{
						return mInternal->count(value);
					}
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

					bool empty() const
					{
						return mInternal->empty();
					}

					void clear()
					{
						mInternal->clear();
					}

					size_t size() const
					{
						return mInternal->size();
					}

					const value_type &front() const
					{
						return mInternal->front();
					}

					const value_type &back() const
					{
						return mInternal->back();
					}

					value_type &front()
					{
						return mInternal->front();
					}

					value_type &back()
					{
						return mInternal->back();
					}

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

			const_view make_const_view() const
			{
				return const_view(*this);
			}

			mutable_view make_mutable_view()
			{
				return mutable_view(*this);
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
}
}
}

#endif
