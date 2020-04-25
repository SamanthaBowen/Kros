#include "Popup.hpp"

#include "PopupButton.hpp"

using namespace std;
using namespace std::placeholders;
using namespace boost::qvm;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Styling;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Containers;

// TODO: Have Popup update style based on PopupButton's Effective Style.

Popup::Popup(PopupButton *button) :
	FilledContainer(button->GetName() + " Popup"),
	mButton(button)
{
	mButtonToggledMaxTravelChangedConnection =
		mButton->AddToggledMaxTravelChangedHandler(bind(&Popup::UpdatePose, this));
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
			const auto toggledTravel = mButton->GetToggledMaxTravel();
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

			Z(offset) = (Z(size) - Z(buttonSize))/2 + toggledTravel;

			SetPose(buttonRelativePose->OffsetBy(Pose(offset)));
			SetSpecifiedVisible(true);
		}
		else
			SetSpecifiedVisible(false); // TODO: We need to not just make it invisible, we need to disable it.
	}
	else
		SetSpecifiedVisible(false);
}
