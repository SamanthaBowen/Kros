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

#ifndef Kros_XrUi_Widgets_Features_CheckBoxButton_hpp
#define Kros_XrUi_Widgets_Features_CheckBoxButton_hpp

#include <functional>

#include "Kros/XrUi/Sources/StorageSource.hpp"
#include "Kros/XrUi/Widgets/ButtonBase.hpp"

#include "Label.hpp"
#include "WrapperFeature.hpp"

namespace Kros::XrUi::Widgets::Features
{
	//! \brief A button that toggles a binded boolean when pressed.
	class CheckBoxButton :
		public WrapperFeature<bool, ButtonBase>
	{
		public:
			CheckBoxButton();
			CheckBoxButton(Utils::Text::utf8 name);
			CheckBoxButton(Utils::Text::utf8 name, std::shared_ptr<Sources::Source<bool>> source);
			CheckBoxButton(Utils::Text::utf8 name, bool value);
			CheckBoxButton(std::shared_ptr<Sources::Source<bool>> source);
			CheckBoxButton(bool value);

			virtual ~CheckBoxButton() = default;
		private:
			std::unique_ptr<Label> mLabel;

			Styling::StylePseudoTagSwitch<1> mStylePressedSwitch;
			Styling::StylePseudoTagSwitch<2> mStyleToggledSwitch;

			boost::signals2::scoped_connection mPressedConnection;
			boost::signals2::scoped_connection mReleasedConnection;

			virtual void HandleValueChanged(const std::optional<bool> &oldValue, const std::optional<bool> &newValue) override;
	};
}

#endif
