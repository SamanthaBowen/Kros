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

#ifndef Kros_Utils_Pointers_managed_unique_ptr_hpp
#define Kros_Utils_Pointers_managed_unique_ptr_hpp

#include <memory>

namespace Kros::Utils
{
	template <typename T>
	class managed_unique_ptr;

	namespace detail
	{
		class managed_unique_ptr_control_block
		{
			public:
				virtual ~managed_unique_ptr_control_block() = default;

				virtual std::shared_ptr<void> get_pointer() && = 0;
		};

		template <typename T, typename Deleter>
		class managed_unique_ptr_control_block_impl :
			public managed_unique_ptr_control_block
		{
			template <typename U>
			friend class Utils::managed_unique_ptr;

			public:
				virtual ~managed_unique_ptr_control_block_impl() = default;

				virtual std::shared_ptr<void> get_pointer() && override;
			private:
				std::unique_ptr<T, Deleter> mPtr;

				managed_unique_ptr_control_block_impl(std::unique_ptr<T, Deleter> ptr);
		};
	}

	/*!
		\brief Similar to std::unique_ptr, but has shared_ptr-like features such as a type erased destructor.

		\tparam T The element type.
	*/
	template <typename T>
	class managed_unique_ptr
	{
		template <typename U>
		friend class Utils::managed_unique_ptr;

		public:
			constexpr managed_unique_ptr();
			constexpr managed_unique_ptr(std::nullptr_t other);

			template <typename U>
			constexpr managed_unique_ptr(managed_unique_ptr<U> &&other);

			template <typename U>
			constexpr managed_unique_ptr(managed_unique_ptr<U> managed, T *pointer);

			template <typename U, typename Deleter>
			constexpr managed_unique_ptr(std::unique_ptr<U, Deleter> other);

			template <typename U, typename Deleter>
			constexpr managed_unique_ptr(std::unique_ptr<U, Deleter> other, T *pointer);

			constexpr operator std::shared_ptr<T>() &&;

			constexpr T &operator *() const;
			constexpr T *operator ->() const;

			constexpr T *get() const;
		private:
			class control_block;

			std::unique_ptr<detail::managed_unique_ptr_control_block> mControlBlock;
			T *mPtr;
	};

	template <typename T, typename Deleter>
	inline detail::managed_unique_ptr_control_block_impl<T, Deleter>::managed_unique_ptr_control_block_impl(std::unique_ptr<T, Deleter> ptr) :
		mPtr(std::move(ptr))
	{
	}

	template <typename T, typename Deleter>
	std::shared_ptr<void> detail::managed_unique_ptr_control_block_impl<T, Deleter>::get_pointer() &&
	{
		return std::move(mPtr);
	}

	template <typename T>
	inline constexpr managed_unique_ptr<T>::managed_unique_ptr() :
		mPtr(nullptr)
	{
	}

	template <typename T>
	inline constexpr managed_unique_ptr<T>::managed_unique_ptr(std::nullptr_t other) :
		mControlBlock(other),
		mPtr(other)
	{
	}

	template <typename T>
	template <typename U>
	inline constexpr managed_unique_ptr<T>::managed_unique_ptr(managed_unique_ptr<U> &&other) :
		mControlBlock(std::move(other.mControlBlock)),
		mPtr(std::exchange(other.mPtr, nullptr))
	{
	}

	template <typename T>
	template <typename U>
	inline constexpr managed_unique_ptr<T>::managed_unique_ptr(managed_unique_ptr<U> managed, T *pointer) :
		mControlBlock(std::move(std::exchange(managed, nullptr).mControlBlock)),
		mPtr(pointer)
	{
	}

	template <typename T>
	template <typename U, typename Deleter>
	inline constexpr managed_unique_ptr<T>::managed_unique_ptr(std::unique_ptr<U, Deleter> other)
	{
		mPtr = other.get();
		mControlBlock =
			std::unique_ptr<detail::managed_unique_ptr_control_block>(new detail::managed_unique_ptr_control_block_impl<U, Deleter>(std::move(other)));
	}

	template <typename T>
	template <typename U, typename Deleter>
	inline constexpr managed_unique_ptr<T>::managed_unique_ptr(std::unique_ptr<U, Deleter> other, T *pointer) :
		managed_unique_ptr(managed_unique_ptr<U>(std::move(other)), pointer)
	{
	}

	template <typename T>
	inline constexpr managed_unique_ptr<T>::operator std::shared_ptr<T>() &&
	{
		return std::shared_ptr<T>(mControlBlock ? std::move(*std::exchange(mControlBlock, nullptr)).get_pointer() : nullptr, std::exchange(mPtr, nullptr));
	}

	template <typename T>
	inline constexpr T &managed_unique_ptr<T>::operator *() const
	{
		return *mPtr;
	}

	template <typename T>
	inline constexpr T *managed_unique_ptr<T>::operator ->() const
	{
		return mPtr;
	}

	template <typename T>
	inline constexpr T *managed_unique_ptr<T>::get() const
	{
		return mPtr;
	}
}

#endif
