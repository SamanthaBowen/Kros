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

#ifndef Kros_Utils_Memory_unique_any_ptr_hpp
#define Kros_Utils_Memory_unique_any_ptr_hpp

#include <memory>

namespace Kros::Utils
{
	/*!
		\brief Similar to unique_ptr, but it can hold an object of any type.
	*/
	class unique_any_ptr
	{
		public:
			constexpr unique_any_ptr();
			constexpr unique_any_ptr(std::nullptr_t ptr);
			unique_any_ptr(unique_any_ptr &&obj);

			template <typename T>
			unique_any_ptr(std::unique_ptr<T> ptr);

			template <typename T>
			explicit unique_any_ptr(T *ptr);

			~unique_any_ptr();

			unique_any_ptr &operator=(unique_any_ptr &&rhs);
			unique_any_ptr &operator=(std::nullptr_t rhs);

			operator bool() const;

			void *release();
			void *get() const;
		private:
			using Deleter = void(void*);

			void *mPtr;
			Deleter *mDeleter;
	};

	inline constexpr unique_any_ptr::unique_any_ptr() :
		mPtr(nullptr),
		mDeleter(nullptr)
	{
	}

	inline constexpr unique_any_ptr::unique_any_ptr(std::nullptr_t ptr) :
		mPtr(ptr),
		mDeleter(nullptr)
	{
	}

	inline unique_any_ptr::unique_any_ptr(unique_any_ptr &&obj) :
		mPtr(std::exchange(obj.mPtr, nullptr)),
		mDeleter(std::exchange(obj.mDeleter, nullptr))
	{
	}

	template <typename T>
	inline unique_any_ptr::unique_any_ptr(std::unique_ptr<T> ptr) :
		mPtr(ptr.get()),
		mDeleter([deleter { ptr.get_deleter() }](void *x) { deleter((T*)(x)); })
	{
		ptr.release();
	}

	template <typename T>
	inline unique_any_ptr::unique_any_ptr(T *ptr) :
		mPtr(ptr),
		mDeleter([](void *x) { delete (T*)(x); })
	{
	}

	inline unique_any_ptr::~unique_any_ptr()
	{
		if (mPtr)
			mDeleter(mPtr);
	}

	inline unique_any_ptr &unique_any_ptr::operator =(unique_any_ptr &&rhs)
	{
		auto oldPtr = std::exchange(mPtr, rhs.mPtr);
		auto oldDeleter = std::exchange(mDeleter, rhs.mDeleter);

		if (oldPtr)
			oldDeleter(oldPtr);

		return *this;
	}

	inline unique_any_ptr &unique_any_ptr::operator =(std::nullptr_t rhs)
	{
		auto oldPtr = std::exchange(mPtr, rhs);
		auto oldDeleter = std::exchange(mDeleter, rhs);

		if (oldPtr)
			oldDeleter(oldPtr);

		return *this;
	}

	inline unique_any_ptr::operator bool() const
	{
		return mPtr;
	}

	inline void *unique_any_ptr::release()
	{
		auto ptr = std::exchange(mPtr, nullptr);
		mDeleter = nullptr;

		return ptr;
	}

	inline void *unique_any_ptr::get() const
	{
		return mPtr;
	}
}

#endif
