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

#ifndef Kros_Aux_Input_WrapperVariable_hpp
#define Kros_Aux_Input_WrapperVariable_hpp

#include "../Variable.hpp"

namespace Kros::Aux::Input::Variables
{
	template <typename T>
	class WrapperVariable;

	template <typename T>
	class WrapperVariable final :
		public Variable<T>
	{
		public:
			using typename Variable<const T>::ValueChangedEvent;
			using typename Variable<const T>::ValueChangedHandler;

			WrapperVariable(std::shared_ptr<Variable<T>> inner);
			virtual ~WrapperVariable() = default;

			virtual T GetValue() const override final;
			virtual boost::signals2::connection AddValueChangedHandler(ValueChangedHandler &&handler) override final;
			virtual void SetValue(const T &value) override final;

			void SetInnerVariable(std::shared_ptr<Variable<T>> source);
		private:
			std::shared_ptr<Variable<T>> mInner;
			boost::signals2::scoped_connection mInnerValueChangedConnection;
			ValueChangedEvent mValueChanged;
	};

	template <typename T>
	class WrapperVariable<const T> final :
		public Variable<const T>
	{
		public:
			using typename Variable<const T>::ValueChangedEvent;
			using typename Variable<const T>::ValueChangedHandler;

			WrapperVariable(std::shared_ptr<Variable<const T>> inner);
			virtual ~WrapperVariable() = default;

			virtual T GetValue() const override final;
			virtual boost::signals2::connection AddValueChangedHandler(ValueChangedHandler &&handler) override final;

			void SetInnerVariable(std::shared_ptr<Variable<const T>> source);
		private:
			std::shared_ptr<Variable<const T>> mInner;
			boost::signals2::scoped_connection mInnerValueChangedConnection;
			ValueChangedEvent mValueChanged;
	};

	template <typename T>
	inline WrapperVariable<T>::WrapperVariable(std::shared_ptr<Variable<T>> inner) :
		mInner(std::move(inner))
	{
	}

	template <typename T>
	inline WrapperVariable<const T>::WrapperVariable(std::shared_ptr<Variable<const T>> inner) :
		mInner(std::move(inner))
	{
		mInnerValueChangedConnection =
			mInner->AddValueChangedHandler([this](auto &&o, auto &&n) { mValueChanged(o, n); });
	}

	template <typename T>
	inline T WrapperVariable<T>::GetValue() const
	{
		return mInner->GetValue();
	}

	template <typename T>
	inline T WrapperVariable<const T>::GetValue() const
	{
		return mInner->GetValue();
	}

	template <typename T>
	inline boost::signals2::connection WrapperVariable<T>::AddValueChangedHandler(ValueChangedHandler &&handler)
	{
		return mValueChanged.connect(std::move(handler));
	}

	template <typename T>
	inline boost::signals2::connection WrapperVariable<const T>::AddValueChangedHandler(ValueChangedHandler &&handler)
	{
		return mValueChanged.connect(std::move(handler));
	}

	template <typename T>
	inline void WrapperVariable<T>::SetValue(const T &value)
	{
		return mInner->SetValue(value);
	}

	template <typename T>
	inline void WrapperVariable<T>::SetInnerVariable(std::shared_ptr<Variable<T>> variable)
	{
		mInnerValueChangedConnection.disconnect();

		auto oldVariable = std::exchange(mInner, variable);

		mInnerValueChangedConnection =
			mInner->AddValueChanged([this](auto &&o, auto &&n) { mValueChanged(o, n); });

		mValueChanged(oldVariable->GetValue(), mInner->GetValue());
	}

	template <typename T>
	inline void WrapperVariable<const T>::SetInnerVariable(std::shared_ptr<Variable<const T>> variable)
	{
		mInnerValueChangedConnection.disconnect();

		auto oldVariable = std::exchange(mInner, variable);

		mInnerValueChangedConnection =
			mInner->AddValueChangedHandler([this](auto &&o, auto &&n) { mValueChanged(o, n); });

		mValueChanged(oldVariable->GetValue(), mInner->GetValue());
	}
}

#endif
