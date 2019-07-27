#ifndef Unicorn_Aux_Input_StorageState_hpp
#define Unicorn_Aux_Input_StorageState_hpp

#include "State.hpp"

namespace Unicorn::Aux::Input
{
	template <typename T>
	class StorageState;

	template <typename T>
	class StorageState final :
		public State<T>
	{
		public:
			using typename State<const T>::ValueChangedEvent;
			using typename State<const T>::ValueChangedHandler;

			StorageState() = default;
			StorageState(T initialValue);
			virtual ~StorageState() = default;

			virtual T GetValue() const override final;
			virtual boost::signals2::connection AddValueChangedHandler(ValueChangedHandler &&handler) override final;
			virtual void SetValue(const T &value) override final;
		private:
			T mValue;
			ValueChangedEvent mValueChanged;
	};

	template <typename T>
	class StorageState<const T> final :
		public State<const T>
	{
		public:
			using typename State<const T>::ValueChangedEvent;
			using typename State<const T>::ValueChangedHandler;

			StorageState(T value);
			virtual ~StorageState() = default;

			virtual T GetValue() const override final;
			virtual boost::signals2::connection AddValueChangedHandler(ValueChangedHandler &&handler) override final;
		private:
			const T mValue;
	};

	template <typename T>
	inline StorageState<T>::StorageState(T initialValue) :
		mValue(initialValue)
	{
	}

	template <typename T>
	inline StorageState<const T>::StorageState(T value) :
		mValue(value)
	{
	}

	template <typename T>
	inline T StorageState<T>::GetValue() const
	{
		return mValue;
	}

	template <typename T>
	inline T StorageState<const T>::GetValue() const
	{
		return mValue;
	}

	template <typename T>
	inline void StorageState<T>::SetValue(const T &value)
	{
		const auto oldValue = std::exchange(mValue, value);
		mValueChanged(oldValue, mValue);
	}

	template <typename T>
	inline boost::signals2::connection StorageState<T>::AddValueChangedHandler(ValueChangedHandler &&handler)
	{
		return mValueChanged.connect(std::move(handler));
	}

	template <typename T>
	inline boost::signals2::connection StorageState<const T>::AddValueChangedHandler(ValueChangedHandler &&handler)
	{
		return boost::signals2::connection();
	}
}

#endif
