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

#ifndef Kros_XrUi_Widgets_Features_ToggleableHoldButton_hpp
#define Kros_XrUi_Widgets_Features_ToggleableHoldButton_hpp

#include <functional>

#include "WrapperFeature.hpp"
#include "Kros/XrUi/Sources/WrapperSource.hpp"
#include "Kros/XrUi/Widgets/ButtonBase.hpp"

namespace Kros::XrUi::Widgets::Features
{
	// TODO: Disable when Source can not be written.
	//! \brief Button Feature that primarily acts like a HoldButton, but also has a Source that reflects if this is toggled.
	class ToggleableHoldButton :
		public WrapperFeature<bool, ButtonBase>
	{
		public:
			ToggleableHoldButton();
			ToggleableHoldButton(Utils::Text::utf8 name);
			ToggleableHoldButton(Utils::Text::utf8 name, std::shared_ptr<Sources::Source<bool>> source);

			virtual ~ToggleableHoldButton() = default;

			Widget *GetFaceWidget() const;
			void SetFaceWidget(Widget *faceWidget);
			void SetFaceWidget(std::shared_ptr<Widget> faceWidget);

			std::optional<bool> TryGetIsToggled() const;
			bool GetIsToggled() const;
			void SetIsToggled(bool isToggled);
			std::shared_ptr<Sources::Source<bool>> GetIsToggledSource();
			void SetIsToggledSource(std::shared_ptr<Sources::Source<bool>> source);
		private:
			Styling::StylePseudoTagSwitch<1> mStylePressedSwitch;
			Styling::StylePseudoTagSwitch<2> mStyleToggledSwitch;

			boost::signals2::scoped_connection mPressedConnection;
			boost::signals2::scoped_connection mReleasedConnection;

			Sources::WrapperSource<bool> mIsToggledSource;

			void HandleIsToggledChanged(std::optional<bool> oldValue, std::optional<bool> newValue);
	};
}

#endif
