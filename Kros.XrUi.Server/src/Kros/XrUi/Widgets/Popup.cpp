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

#include "Popup.hpp"

#include "PopupButton.hpp"

using namespace std;
using namespace std::placeholders;
using namespace boost::qvm;

using namespace Kros::XrUi;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Styling;
using namespace Kros::XrUi::Widgets;
using namespace Kros::XrUi::Widgets::Containers;

// TODO: Have Popup update style based on PopupButton's Effective Style.

Popup::Popup(PopupButton *button) :
	FilledContainer(button->GetName() + " Popup"),
	mButton(button)
{
	mButtonEffectiveStyleChangedConnection =
		mButton->AddEffectiveStyleChangedHandler(bind(&Popup::UpdatePose, this));
}

void Popup::HandleParentChanged(Entity *oldParent, Entity *newParent)
{
	if (newParent)
	{
		mButtonRelativePoseChanged =
			mButton->GetSpace().AddRelativePoseChangedHandler(newParent->GetSpace(), bind(&Popup::UpdatePose, this));
	}
	else
		mButtonRelativePoseChanged.disconnect();

	UpdatePose();
}

void Popup::HandleEffectiveStyleChanged(const Style &oldEffectiveStyle, const Style &newEffectiveStyle)
{
	UpdatePose();
}

void Popup::HandleSizeChanged(const Geometry::Size &oldSize, const Geometry::Size &newSize)
{
	// HACK: Popup inherits FilledContainer when maybe it shouldn't.
	FilledContainer::HandleSizeChanged(oldSize, newSize);
	UpdatePose();
}

void Popup::UpdatePose()
{
	if (const auto parent = GetParent())
	{
		const auto buttonRelativePose = mButton->GetSpace().GetRelationPose(parent->GetSpace());

		if (buttonRelativePose)
		{
			const auto flow = GetEffectiveStyle().Flows.GetPreferredFlow();
			const auto &size = GetSize();
			const auto &buttonSize = mButton->GetSize();
			const auto travel = mButton->GetEffectiveStyle().Buttons.Travel;
			vec<Length, 3> offset;

			switch (flow.Orientation)
			{
				case Orientation::Horizontal:
					X(offset) = int8_t(flow.PrimaryLinearDirection) * (X(size) - X(buttonSize))/2;
					Y(offset) = int8_t(flow.SecondaryLinearDirection) * (Y(size) + Y(buttonSize))/2;
					break;
				case Orientation::Vertical:
					X(offset) = int8_t(flow.SecondaryLinearDirection) * (X(size) + X(buttonSize))/2;
					Y(offset) = int8_t(flow.PrimaryLinearDirection) * (Y(size) - Y(buttonSize))/2;
					break;
			}

			Z(offset) = (Z(size) - Z(buttonSize))/2 + travel;

			SetPose(buttonRelativePose->OffsetBy(Pose(offset)));
			SetSpecifiedIsPresented(true);
		}
		else
			SetSpecifiedIsPresented(false);
	}
	else
		SetSpecifiedIsPresented(false);
}
