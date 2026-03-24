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

#ifndef Kros_XrUi_Widgets_Features_HoldButton_hpp
#define Kros_XrUi_Widgets_Features_HoldButton_hpp

#include <functional>

#include "WrapperFeature.hpp"
#include "Kros/XrUi/Sources/WrapperSource.hpp"
#include "Kros/XrUi/Widgets/ButtonBase.hpp"

namespace Kros::XrUi::Widgets::Features
{
	// TODO: Disable when Source can not be written.
	//! \brief Button Feature where the binded boolean reflects whether the button is being fully pressed.
	class HoldButton :
		public WrapperFeature<bool, ButtonBase>
	{
		public:
			HoldButton();
			HoldButton(Utils::Text::utf8 name);
			HoldButton(Utils::Text::utf8 name, std::shared_ptr<Sources::Source<bool>> source);

			virtual ~HoldButton() = default;

			Widget *GetFaceWidget() const;
			void SetFaceWidget(Widget *faceWidget);
			void SetFaceWidget(std::shared_ptr<Widget> faceWidget);
		private:
			Styling::StylePseudoTagSwitch<1> mStylePressedSwitch;

			boost::signals2::scoped_connection mPressedConnection;
			boost::signals2::scoped_connection mReleasedConnection;
	};
}

#endif
