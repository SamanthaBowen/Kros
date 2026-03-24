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

#ifndef Kros_Aux_Input_MultiInputMethod_hpp
#define Kros_Aux_Input_MultiInputMethod_hpp

#include "InputMethod.hpp"
#include "detail/MultiInSignal.hpp"
#include "detail/MultiOutSignal.hpp"

namespace Kros::Aux::Input
{
	//! \brief Represents an InputMethod that aggregates multiple InputMethods.
	class MultiInputMethod :
		public InputMethod
	{
		public:
			//! \brief Construct with a set of Actions to receive from inner InputMethods.
			template <typename... Ts>
			MultiInputMethod(Action<Ts>... actions);

			void AddInputMethod(std::shared_ptr<InputMethod> inputMethod);
		private:
			template <typename... Ts>
			static InputMethodBuilder &&AddFields(InputMethodBuilder &&builder, Action<Ts>... actions);

			template <typename T>
			static void AddField(InputMethodBuilder &builder, InSignalAction<T> action);

			template <typename T>
			static void AddField(InputMethodBuilder &builder, OutSignalAction<T> action);

			std::function<void (MultiInputMethod &this_, InputMethod &inputMethod)> mInputMethodAdded;
			std::vector<std::shared_ptr<InputMethod>> mInputMethods;

			template <typename T>
			void HandleInputMethodAddedForAction(InputMethod &inputMethod, InSignalAction<T> action);

			template <typename T>
			void HandleInputMethodAddedForAction(InputMethod &inputMethod, OutSignalAction<T> action);
	};

	template <typename... Ts>
	inline MultiInputMethod::MultiInputMethod(Action<Ts>... actions) :
		InputMethod(AddFields(InputMethodBuilder(), actions...))
	{
		mInputMethodAdded =
			[actions...](auto &this_, auto &inputMethod)
			{
				(this_.HandleInputMethodAddedForAction(inputMethod, actions), ...);
			};
	}

	inline void MultiInputMethod::AddInputMethod(std::shared_ptr<InputMethod> inputMethod)
	{
		for (const auto &im : mInputMethods)
		{
			if (im == inputMethod)
				return;
		}

		mInputMethodAdded(*this, *inputMethod);
		mInputMethods.push_back(std::move(inputMethod));
	}

	template <typename... Ts>
	inline InputMethod::InputMethodBuilder &&MultiInputMethod::AddFields
	(
		InputMethodBuilder &&builder, Action<Ts>... actions
	)
	{
		(AddField(builder, actions), ...);
		return std::move(builder);
	}

	template <typename T>
	inline void MultiInputMethod::AddField(InputMethodBuilder &builder, InSignalAction<T> action)
	{
		builder.AddField(action, std::make_shared<detail::MultiInSignal<T>>());
	}

	template <typename T>
	inline void MultiInputMethod::AddField(InputMethodBuilder &builder, OutSignalAction<T> action)
	{
		builder.AddField(action, std::make_shared<detail::MultiOutSignal<T>>());
	}

	template <typename T>
	inline void MultiInputMethod::HandleInputMethodAddedForAction(InputMethod &inputMethod, InSignalAction<T> action)
	{
		Access<std::shared_ptr<detail::MultiInSignal<T>>>(action)->AddOther(inputMethod.Access(action));
	}

	template <typename T>
	inline void MultiInputMethod::HandleInputMethodAddedForAction(InputMethod &inputMethod, OutSignalAction<T> action)
	{
		Access<std::shared_ptr<detail::MultiOutSignal<T>>>(action)->AddOther(inputMethod.Access(action));
	}
}

#endif
