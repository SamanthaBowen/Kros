#ifndef Unicorn_Utils_locked_ptr_hpp
#define Unicorn_Utils_locked_ptr_hpp

#include <mutex>

namespace Unicorn::Utils
{
	template <typename T, typename Lock=std::unique_lock<std::recursive_mutex>>
	class locked_ptr
	{
		public:
			using mutex_type = typename Lock::mutex_type;

			locked_ptr(T *ptr, Lock &&lock);
			locked_ptr(T *ptr, mutex_type &mutex);

			T &operator *() const;
			T *operator ->() const;

			T *get() const;
		private:
			T *mPtr;
			Lock mLock;
	};

	template <typename T, typename Lock>
	locked_ptr<T, Lock>::locked_ptr(T *ptr, Lock &&lock) :
		mPtr(ptr),
		mLock(std::move(lock))
	{
	}

	template <typename T, typename Lock>
	locked_ptr<T, Lock>::locked_ptr(T *ptr, mutex_type &mutex) :
		mPtr(ptr),
		mLock(mutex)
	{
	}

	template <typename T, typename Lock>
	T &locked_ptr<T, Lock>::operator *() const
	{
		return *mPtr;
	}

	template <typename T, typename Lock>
	T *locked_ptr<T, Lock>::operator ->() const
	{
		return mPtr;
	}

	template <typename T, typename Lock>
	T *locked_ptr<T, Lock>::get() const
	{
		return mPtr;
	}
}

#endif
