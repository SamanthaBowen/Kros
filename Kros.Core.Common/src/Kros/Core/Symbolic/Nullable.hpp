#ifndef Kros_Core_Symbolic_Nullable_hpp
#define Kros_Core_Symbolic_Nullable_hpp

namespace Kros::Core
{
	template <typename T>
	class Nullable
	{
		public:
			Nullable(std::nullptr_t other);
			Nullable(T other);
			Nullable(std::optional<T> other);
			explicit Nullable(Object other);

			operator const std::optional<T>&() const&;
			operator std::optional<T>&&() &&;
			operator Object() const;
			explicit operator T() const;

			bool operator ==(const Nullable& rhs) const;
			bool operator !=(const Nullable& rhs) const;

			bool is_notnull() const;

			const T& value() const&;
			T& value() &;
			T&& value() &&;
		private:
			std::optional<T> mValue;
	};

	template <typename T>
	inline Nullable<T>::Nullable(std::nullptr_t other) :
		mValue(std::nullopt)
	{
	}

	template <typename T>
	inline Nullable<T>::Nullable(T other) :
		mValue(std::move(other))
	{
	}

	template <typename T>
	inline Nullable<T>::Nullable(std::optional<T> other) :
		mValue(std::move(other))
	{
	}

	template <typename T>
	inline Nullable<T>::Nullable(Object other) :
		Nullable((T)std::move(other))
	{
	}

	template <typename T>
	Nullable<T>::operator const std::optional<T>&() const&
	{
		return mValue;
	}

	template <typename T>
	Nullable<T>::operator std::optional<T>&&() &&
	{
		return std::move(mValue);
	}

	template <typename T>
	inline Nullable<T>::operator Object() const
	{
		if (mValue)
			return *mValue;
		else
			return nullptr;
	}

	template <typename T>
	inline Nullable<T>::operator T() const
	{
		return value();
	}

	template <typename T>
	inline bool Nullable<T>::operator ==(const Nullable& rhs) const
	{
		return mValue == rhs.mValue;
	}

	template <typename T>
	inline bool Nullable<T>::operator !=(const Nullable& rhs) const
	{
		return mValue != rhs.mValue;
	}

	template <typename T>
	bool Nullable<T>::is_notnull() const
	{
		return mValue.has_value();
	}

	template <typename T>
	inline const T& Nullable<T>::value() const&
	{
		return mValue.value();
	}

	template <typename T>
	inline T& Nullable<T>::value() &
	{
		return mValue.value();
	}

	template <typename T>
	inline T&& Nullable<T>::value() &&
	{
		return std::move(mValue).value();
	}
};

#endif
