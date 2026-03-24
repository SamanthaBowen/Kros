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

#ifndef Kros_Utils_hashable_weak_ptr_hpp
#define Kros_Utils_hashable_weak_ptr_hpp

#include <memory>
#include <stdexcept>

namespace Kros::Utils
{
	/*!
		\brief Similar to weak_ptr<T>, but it can be hashed like a regular pointer can be.

		\tparam T The element type.
	*/
	template <typename T>
	class hashable_weak_ptr
	{
		public:
			hashable_weak_ptr(const std::shared_ptr<T> &ptr);

			bool operator==(const hashable_weak_ptr &rhs) const;
			size_t hash_code() const;

			//! \brief Try to get pointer using weak_ptr<T>::lock.
			std::shared_ptr<T> lock() const noexcept;

			bool expired() const noexcept;
		private:
			std::weak_ptr<T> mWeak;
			T *mRaw;
	};

	template <typename T>
	inline hashable_weak_ptr<T>::hashable_weak_ptr(const std::shared_ptr<T> &ptr) :
		mWeak(ptr),
		mRaw(ptr.get())
	{
	}

	template <typename T>
	inline bool hashable_weak_ptr<T>::operator==(const hashable_weak_ptr &rhs) const
	{
		const auto &ownerLess = std::owner_less<std::weak_ptr<T>>();

		return
			(mRaw == rhs.mRaw) &&
			(!ownerLess(mWeak, rhs.mWeak) && !ownerLess(rhs.mWeak, mWeak));
	}

	template <typename T>
	inline size_t hashable_weak_ptr<T>::hash_code() const
	{
		return std::hash<T*>()(mRaw);
	}

	template <typename T>
	inline std::shared_ptr<T> hashable_weak_ptr<T>::lock() const noexcept
	{
		return mWeak.lock();
	}

	template <typename T>
	inline bool hashable_weak_ptr<T>::expired() const noexcept
	{
		return mWeak.expired();
	}

	template <typename T>
	inline size_t hash_value(const hashable_weak_ptr<T> &obj)
	{
		return obj.hash_code();
	}
}

namespace std
{
	template <typename T>
	struct hash<Kros::Utils::hashable_weak_ptr<T>>
	{
		size_t operator()(const Kros::Utils::hashable_weak_ptr<T> &obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
