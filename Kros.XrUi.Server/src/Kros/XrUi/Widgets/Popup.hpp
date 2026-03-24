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

#ifndef Kros_XrUi_Widgets_Popup_hpp
#define Kros_XrUi_Widgets_Popup_hpp

#include <boost/qvm/vec.hpp>
#include <Kros/Utils/Text/utf.hpp>

#include "Containers/FilledContainer.hpp"

namespace Kros::XrUi::Widgets
{
	class PopupButton;

	//! \brief A FilledContainer that is opend and closed by a PopupButton.
	class Popup :
		public Containers::FilledContainer
	{
		friend PopupButton;

		public:
			virtual ~Popup() = default;
		protected:
			virtual void HandleSizeChanged(const Geometry::Size &oldSize, const Geometry::Size &newSize) override;
		private:
			PopupButton *mButton;
			boost::signals2::scoped_connection mButtonEffectiveStyleChangedConnection;
			boost::signals2::scoped_connection mButtonRelativePoseChanged;

			Popup(PopupButton *button);

			virtual void HandleParentChanged(Entity *oldParent, Entity *newParent) override;
			virtual void HandleEffectiveStyleChanged(const Styling::Style &oldEffectiveStyle, const Styling::Style &newEffectiveStyle) override;

			void UpdatePose();
	};
}

#endif
