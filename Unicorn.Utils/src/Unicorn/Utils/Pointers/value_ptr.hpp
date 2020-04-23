#ifndef Unicorn_Utils_Pointers_value_ptr_hpp
#define Unicorn_Utils_Pointers_value_ptr_hpp

#include <memory>

namespace Unicorn::Utils
{
	/*!
		\brief A value-semantics pointer.

		The idea for this kind of pointer is not unique and alternative implementations can be found on the Web.
		This is also similar to `poly_any`, but this does not support polymorphic types and does not require that the element type implement `clonable`.

		\tparam T The element type.
	*/
	template <typename T>
	class value_ptr
	{
		public:
			value_ptr();
			value_ptr(std::nullptr_t other);
			value_ptr(const T &other);
			value_ptr(T &&other);
			value_ptr(const value_ptr<T> &other);
			value_ptr(value_ptr<T> &&other);

			explicit operator bool() const noexcept;

			value_ptr &operator =(std::nullptr_t rhs);
			value_ptr &operator =(const T &rhs);
			value_ptr &operator =(T &&rhs);
			value_ptr &operator =(const value_ptr<T> &rhs);
			value_ptr &operator =(value_ptr<T> &&rhs);

			bool operator==(const T &rhs) const;
			bool operator!=(const T &rhs) const;
			bool operator==(const value_ptr<T> &rhs) const;
			bool operator!=(const value_ptr<T> &rhs) const;

			const T &operator *() const&;
			T &operator *() &;
			T &&operator *() &&;
			const T *operator ->() const;
			T *operator ->();

			size_t hash_code() const;
		private:
			std::unique_ptr<T> mPtr;
	};

	template <typename T>
	inline value_ptr<T>::value_ptr()
	{
	}

	template <typename T>
	inline value_ptr<T>::value_ptr(std::nullptr_t other) :
		mPtr(other)
	{
	}

	template <typename T>
	inline value_ptr<T>::value_ptr(const T &other) :
		mPtr(std::make_unique<T>(other))
	{
	}

	template <typename T>
	inline value_ptr<T>::value_ptr(T &&other) :
		mPtr(std::make_unique<T>(std::move(other)))
	{
	}

	template <typename T>
	inline value_ptr<T>::value_ptr(const value_ptr<T> &other) :
		mPtr(other ? std::make_unique<T>(*other) : std::unique_ptr<T>(nullptr))
	{
	}

	template <typename T>
	inline value_ptr<T>::value_ptr(value_ptr<T> &&other) :
		mPtr(std::move(other.mPtr))
	{
	}

	template <typename T>
	inline value_ptr<T>::operator bool() const noexcept
	{
		return bool(mPtr);
	}

	template <typename T>
	inline value_ptr<T> &value_ptr<T>::operator =(std::nullptr_t rhs)
	{
		mPtr = rhs;
		return *this;
	}

	template <typename T>
	inline value_ptr<T> &value_ptr<T>::operator =(const T &rhs)
	{
		mPtr = std::make_unique<T>(rhs);
		return *this;
	}

	template <typename T>
	inline value_ptr<T> &value_ptr<T>::operator =(T &&rhs)
	{
		mPtr = std::make_unique<T>(std::move(rhs));
		return *this;
	}

	template <typename T>
	inline value_ptr<T> &value_ptr<T>::operator =(const value_ptr<T> &rhs)
	{
		if (rhs)
			return (*this = *rhs);
		else
			return (*this = nullptr);
	}

	template <typename T>
	inline value_ptr<T> &value_ptr<T>::operator =(value_ptr<T> &&rhs)
	{
		mPtr = std::move(rhs.mPtr);
		return *this;
	}

	template <typename T>
	inline bool value_ptr<T>::operator ==(const T &rhs) const
	{
		return mPtr ? (*mPtr == rhs) : false;
	}

	template <typename T>
	inline bool value_ptr<T>::operator !=(const T &rhs) const
	{
		return mPtr ? (*mPtr != rhs) : true;
	}

	template <typename T>
	inline bool value_ptr<T>::operator ==(const value_ptr &rhs) const
	{
		return
			mPtr ?
				(rhs.mPtr ? (*mPtr == *rhs.mPtr) : false) :
				!bool(rhs.mPtr);
	}

	template <typename T>
	inline bool value_ptr<T>::operator !=(const value_ptr &rhs) const
	{
		return
			mPtr ?
				(rhs.mPtr ? (*mPtr != *rhs.mPtr) : true) :
				bool(rhs.mPtr);
	}

	template <typename T>
	inline const T &value_ptr<T>::operator *() const&
	{
		return *mPtr;
	}

	template <typename T>
	inline T &value_ptr<T>::operator *() &
	{
		return *mPtr;
	}

	template <typename T>
	inline T &&value_ptr<T>::operator *() &&
	{
		return std::move(*mPtr);
	}

	template <typename T>
	inline const T *value_ptr<T>::operator ->() const
	{
		return mPtr.get();
	}

	template <typename T>
	inline T *value_ptr<T>::operator ->()
	{
		return mPtr.get();
	}

	template <typename T>
	inline size_t value_ptr<T>::hash_code() const
	{
		// Similar to optional<T>'s hash as layout by C++ standard library documentation.
		return
			mPtr ?
				std::hash<std::remove_const_t<T>>()(*mPtr) :
				std::hash<std::nullptr_t>()(nullptr);
	}

	template <typename T>
	inline size_t hash_value(const value_ptr<T> &obj)
	{
		return obj.hash_code();
	}
}

namespace std
{
	template <typename T>
	struct hash<Unicorn::Utils::value_ptr<T>>
	{
		size_t operator()(const Unicorn::Utils::value_ptr<T> &obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
