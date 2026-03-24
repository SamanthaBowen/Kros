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

#ifndef Kros_XrUi_Input_VirtualKeyboard
#define Kros_XrUi_Input_VirtualKeyboard

#include <unordered_map>
#include <list>
#include <Kros/Aux/Input/Component.hpp>

#include "SimpleKeyboard.hpp"

#include "Kros/XrUi/Widgets/WrapperWidget.hpp"
#include "Kros/XrUi/Widgets/Containers/LinearContainer.hpp"

namespace Kros::XrUi::Input
{
	namespace detail
	{
		class KeyButton;
	}

	//! \brief Widget that works as a Keyboard Controller.
	class VirtualKeyboard :
		public Widgets::WrapperWidget<Widgets::Containers::LinearContainer>,
		public SimpleKeyboard
	{
		public:
			VirtualKeyboard();
		private:
			static Controller::ControllerBuilder CreateKeyboardBuilder();

			std::unordered_map<Aux::Input::Component<void>, std::array<std::optional<Utils::Text::utf8>, 4>> mKeyLabels;

			void SetupKeyLabels();
			void SetupKeys();

			void CreateKeyLabel
			(
				Aux::Input::Component<void> component,
				std::optional<Utils::Text::utf8> l0 = std::nullopt,
				std::optional<Utils::Text::utf8> l1 = std::nullopt,
				std::optional<Utils::Text::utf8> l2 = std::nullopt,
				std::optional<Utils::Text::utf8> l3 = std::nullopt
			);

			std::unique_ptr<detail::KeyButton> CreateKey(Aux::Input::Component<void> component, float widthRatio = 1, float heightRatio = 1);
	};
}

#endif
