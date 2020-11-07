#ifndef Unicorn_Utils_hashable_weak_ptr_hpp
#define Unicorn_Utils_hashable_weak_ptr_hpp

#include <memory>
#include <stdexcept>

namespace Unicorn::Utils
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

			/*!
				\brief Try to get pointer using weak_ptr<T>::lock.
			*/
			std::shared_ptr<T> lock() const noexcept;
		private:
			std::weak_ptr<T> mWeak;
			T *mRaw;
	};

	template <typename T>
	hashable_weak_ptr<T>::hashable_weak_ptr(const std::shared_ptr<T> &ptr) :
		mWeak(ptr),
		mRaw(ptr.get())
	{
	}

	template <typename T>
	bool hashable_weak_ptr<T>::operator==(const hashable_weak_ptr &rhs) const
	{
		const auto &ownerLess = std::owner_less<std::weak_ptr<T>>();

		return
			(mRaw == rhs.mRaw) &&
			(!ownerLess(mWeak, rhs.mWeak) && !ownerLess(rhs.mWeak, mWeak));
	}

	template <typename T>
	size_t hashable_weak_ptr<T>::hash_code() const
	{
		return std::hash<T*>()(mRaw);
	}

	template <typename T>
	std::shared_ptr<T> hashable_weak_ptr<T>::lock() const noexcept
	{
		return mWeak.lock();
	}

	template <typename T>
	size_t hash_value(const hashable_weak_ptr<T> &obj)
	{
		return obj.hash_code();
	}
}

namespace std
{
	template <typename T>
	struct hash<Unicorn::Utils::hashable_weak_ptr<T>>
	{
		size_t operator()(const Unicorn::Utils::hashable_weak_ptr<T> &obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
