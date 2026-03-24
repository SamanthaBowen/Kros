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

#ifndef Kros_XrUi_Input_SourceVariable_hpp
#define Kros_XrUi_Input_SourceVariable_hpp

#include <Kros/Aux/Input/Variable.hpp>

#include "Kros/XrUi/Sources/Source.hpp"

namespace Kros::XrUi::Input
{
	//! \brief Aux::Input::Variable implemented using a XrUi::Sources::Source.
	template <typename T>
	class SourceVariable;

	template <typename T>
	class SourceVariable final :
		public Aux::Input::Variable<T>
	{
		public:
			using ValueChangedEvent = typename boost::signals2::signal<void (const T &oldValue, const T &newValue)>;
			using ValueChangedHandler = typename ValueChangedEvent::slot_type;

			SourceVariable(std::shared_ptr<Sources::Source<T>> source);
			virtual ~SourceVariable() = default;

			virtual T GetValue() const override final;
			virtual boost::signals2::connection AddValueChangedHandler(ValueChangedHandler &&handler) override final;
			virtual void SetValue(const T &value) override final;

			const std::shared_ptr<Sources::Source<T>> &GetInnerSource();
		private:
			std::shared_ptr<Sources::Source<T>> mSource;
	};

	template <typename T>
	class SourceVariable<const T> final :
		public Aux::Input::Variable<const T>
	{
		public:
			using ValueChangedEvent = typename boost::signals2::signal<void (const T &oldValue, const T &newValue)>;
			using ValueChangedHandler = typename ValueChangedEvent::slot_type;

			SourceVariable(std::shared_ptr<Sources::Source<T>> source);
			virtual ~SourceVariable() = default;

			virtual T GetValue() const override final;
			virtual boost::signals2::connection AddValueChangedHandler(ValueChangedHandler &&handler) override final;
		private:
			std::shared_ptr<Sources::Source<T>> mSource;
	};

	template <typename T>
	inline SourceVariable<T>::SourceVariable(std::shared_ptr<Sources::Source<T>> source) :
		mSource(std::move(source))
	{
	}

	template <typename T>
	inline SourceVariable<const T>::SourceVariable(std::shared_ptr<Sources::Source<T>> source) :
		mSource(std::move(source))
	{
	}

	template <typename T>
	inline T SourceVariable<T>::GetValue() const
	{
		return mSource->GetValue();
	}

	template <typename T>
	inline T SourceVariable<const T>::GetValue() const
	{
		return mSource->GetValue();
	}

	template <typename T>
	inline void SourceVariable<T>::SetValue(const T &value)
	{
		mSource->SetValue(value);
	}

	template <typename T>
	inline boost::signals2::connection SourceVariable<T>::AddValueChangedHandler(ValueChangedHandler &&handler)
	{
		return mSource->AddValueChangedHandler([handler { std::move(handler) }](auto &&o, auto &&n) { handler(*o, *n); });
	}

	template <typename T>
	inline boost::signals2::connection SourceVariable<const T>::AddValueChangedHandler(ValueChangedHandler &&handler)
	{
		return mSource->AddValueChangedHandler([handler { std::move(handler) }](auto &&o, auto &&n) { handler(*o, *n); });
	}

	template <typename T>
	inline const std::shared_ptr<Sources::Source<T>> &SourceVariable<T>::GetInnerSource()
	{
		return mSource;
	}
}

#endif
