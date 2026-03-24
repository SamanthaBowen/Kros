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

#ifndef Kros_Utils_locked_ptr_hpp
#define Kros_Utils_locked_ptr_hpp

#include <memory>
#include <mutex>

namespace Kros::Utils
{
	/*!
		\brief A smart pointer type that holds an internal pointer and a concurrency lock.

		\tparam Pointer The type of the internal pointer
		\tparam Lock The type of the concurrency lock.
	*/
	template <typename Pointer, typename Lock>
	class basic_locked_ptr
	{
		template <typename P2, typename L2>
		friend class Utils::basic_locked_ptr;

		public:
			using element_type = typename std::pointer_traits<Pointer>::element_type;
			using mutex_type = typename Lock::mutex_type;

			basic_locked_ptr();
			basic_locked_ptr(Pointer ptr, Lock &&lock);
			basic_locked_ptr(Pointer ptr, mutex_type &mutex);

			// TODO: Document that this is the aliasing constructor.
			template <typename P2>
			basic_locked_ptr(basic_locked_ptr<P2, Lock> &&locked, Pointer ptr);

			explicit operator bool() const;

			element_type &operator *() const;
			element_type *operator ->() const;

			const Pointer &get() const;
		private:
			Pointer mPtr;
			Lock mLock;

			Lock &&release_lock() &&;
	};

	/*!
		\brief A smart pointer type that holds an internal raw pointer and a unique_lock on a recursive_mutex.

		\tparam T The element type of the pointer.
	*/
	template <typename T, typename Lock=std::unique_lock<std::recursive_mutex>>
	class locked_ptr :
		public basic_locked_ptr<T*, Lock>
	{
		public:
			using element_type = typename basic_locked_ptr<T*, Lock>::element_type;
			using mutex_type = typename basic_locked_ptr<T*, Lock>::mutex_type;

			locked_ptr() = default;

			inline locked_ptr(T *ptr, Lock &&lock) :
				basic_locked_ptr<T*, Lock>(ptr, std::move(lock))
			{
			}

			inline locked_ptr(T *ptr, mutex_type &mutex) :
				basic_locked_ptr<T*, Lock>(ptr, mutex)
			{
			}

			template <typename P2>
			inline locked_ptr(basic_locked_ptr<P2, Lock> &&locked, T *ptr) :
				basic_locked_ptr<T*, Lock>(std::move(locked), ptr)
			{
			}
	};

	template <typename T, typename Lock=std::unique_lock<std::recursive_mutex>>
	using locked_unique_ptr = basic_locked_ptr<std::unique_ptr<T>, Lock>;

	template <typename Pointer, typename Lock>
	inline basic_locked_ptr<Pointer, Lock>::basic_locked_ptr() :
		mPtr(nullptr),
		mLock()
	{
	}

	template <typename Pointer, typename Lock>
	inline basic_locked_ptr<Pointer, Lock>::basic_locked_ptr(Pointer ptr, Lock &&lock) :
		mPtr(std::move(ptr)),
		mLock(std::move(lock))
	{
	}

	template <typename Pointer, typename Lock>
	inline basic_locked_ptr<Pointer, Lock>::basic_locked_ptr(Pointer ptr, mutex_type &mutex) :
		mPtr(std::move(ptr)),
		mLock(mutex)
	{
	}

	template <typename Pointer, typename Lock>
	template <typename P2>
	inline basic_locked_ptr<Pointer, Lock>::basic_locked_ptr(basic_locked_ptr<P2, Lock> &&locked, Pointer ptr) :
		mPtr(std::move(ptr)),
		mLock(std::move(locked).release_lock())
	{
	}

	template <typename Pointer, typename Lock>
	inline basic_locked_ptr<Pointer, Lock>::operator bool() const
	{
		return bool(mPtr);
	}

	template <typename Pointer, typename Lock>
	inline typename basic_locked_ptr<Pointer, Lock>::element_type &basic_locked_ptr<Pointer, Lock>::operator *() const
	{
		return *mPtr;
	}

	template <typename Pointer, typename Lock>
	inline typename basic_locked_ptr<Pointer, Lock>::element_type *basic_locked_ptr<Pointer, Lock>::operator ->() const
	{
		return mPtr;
	}

	template <typename Pointer, typename Lock>
	inline const Pointer &basic_locked_ptr<Pointer, Lock>::get() const
	{
		return mPtr;
	}

	template <typename Pointer, typename Lock>
	inline Lock &&basic_locked_ptr<Pointer, Lock>::release_lock() &&
	{
		mPtr = nullptr;
		return std::move(mLock);
	}
}

#endif
