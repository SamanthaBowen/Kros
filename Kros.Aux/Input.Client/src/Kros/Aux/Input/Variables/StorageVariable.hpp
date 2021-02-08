#ifndef Kros_Aux_Input_StorageVariable_hpp
#define Kros_Aux_Input_StorageVariable_hpp

#include "../Variable.hpp"

namespace Kros::Aux::Input::Variables
{
	/*!
		\brief A Variable that is implemented by a stored variable.

		\tparam T The variable's value type.
	*/
	template <typename T>
	class StorageVariable;

	template <typename T>
	class StorageVariable final :
		public Variable<T>
	{
		public:
			using typename Variable<const T>::ValueChangedEvent;
			using typename Variable<const T>::ValueChangedHandler;

			StorageVariable() = default;
			StorageVariable(T initialValue);
			virtual ~StorageVariable() = default;

			virtual T GetValue() const override final;
			virtual boost::signals2::connection AddValueChangedHandler(ValueChangedHandler &&handler) override final;
			virtual void SetValue(const T &value) override final;
		private:
			T mValue;
			ValueChangedEvent mValueChanged;
	};

	template <typename T>
	class StorageVariable<const T> final :
		public Variable<const T>
	{
		public:
			using typename Variable<const T>::ValueChangedEvent;
			using typename Variable<const T>::ValueChangedHandler;

			StorageVariable(T value);
			virtual ~StorageVariable() = default;

			virtual T GetValue() const override final;
			virtual boost::signals2::connection AddValueChangedHandler(ValueChangedHandler &&handler) override final;
		private:
			const T mValue;
	};

	template <typename T>
	inline StorageVariable<T>::StorageVariable(T initialValue) :
		mValue(initialValue)
	{
	}

	template <typename T>
	inline StorageVariable<const T>::StorageVariable(T value) :
		mValue(value)
	{
	}

	template <typename T>
	inline T StorageVariable<T>::GetValue() const
	{
		return mValue;
	}

	template <typename T>
	inline T StorageVariable<const T>::GetValue() const
	{
		return mValue;
	}

	template <typename T>
	inline void StorageVariable<T>::SetValue(const T &value)
	{
		const auto oldValue = std::exchange(mValue, value);
		mValueChanged(oldValue, mValue);
	}

	template <typename T>
	inline boost::signals2::connection StorageVariable<T>::AddValueChangedHandler(ValueChangedHandler &&handler)
	{
		return mValueChanged.connect(std::move(handler));
	}

	template <typename T>
	inline boost::signals2::connection StorageVariable<const T>::AddValueChangedHandler(ValueChangedHandler &&handler)
	{
		return boost::signals2::connection();
	}
}

#endif
