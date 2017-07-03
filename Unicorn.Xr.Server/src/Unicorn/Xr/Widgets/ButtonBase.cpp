#include "ButtonBase.hpp"

#include <cmath>
#include <limits>

#include <boost/qvm/quat_operations.hpp>

#include "detail/ButtonBlock.hpp"

#include "Unicorn/Xr/detail/Theme.hpp"
#include "Unicorn/Xr/Parts/Plane.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Unicorn::Utils;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Flow;
using namespace Unicorn::Xr::Gestures;
using namespace Unicorn::Xr::Parts;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::detail;

ButtonBase::ButtonBase() :
	Widget("Button Base"),
	mIsPressed(false),
	mZAlignment(ContentAlignment::LinearPosition::Center),
	mBlock(AddChild(yield_shared(new ButtonBlock()))),
	mPlaneTop(AddChild(yield_shared(new Plane()))),
	mPlaneLeft(AddChild(yield_shared(new Plane()))),
	mPlaneRight(AddChild(yield_shared(new Plane()))),
	mPlaneBottom(AddChild(yield_shared(new Plane()))),
	mPlaneBack(AddChild(yield_shared(new Plane())))
{
	double tauDiv4 = acos(0.0);

	mPlaneTop->SetOrientation(rotx_quat(tauDiv4));
	mPlaneLeft->SetOrientation(roty_quat(tauDiv4));
	mPlaneRight->SetOrientation(roty_quat(-tauDiv4));
	mPlaneBottom->SetOrientation(rotx_quat(-tauDiv4));

	mBlockPoseChangedConnection =
		mBlock->AddPoseChangedHandler
		(
			[this](auto &&o, auto &&n)
			{
				double minZ = mBlock->GetMinZ();
				double maxZ = mBlock->GetMaxZ();
				double maxTravel = maxZ - minZ;
				double oldRatio = (maxZ - Z(o.Position))/maxTravel;
				double newRatio = (maxZ - Z(n.Position))/maxTravel;

				HandleTravelRatioChanged(oldRatio, newRatio);
				mTravelRatioChanged(oldRatio, newRatio);

				if (mIsPressed && newRatio <= 0)
				{
					mIsPressed = false;
					mBlock->SetHighlighted(false);
					HandleReleased();
					mReleased();
				}
				else if (!mIsPressed && newRatio >= 1)
				{
					mIsPressed = true;
					mBlock->SetHighlighted(true);
					HandlePressed();
					mPressed();
				}
			}
		);

	SetSize({{0.1, 0.1, 0.1}});
}

ContentAlignment::LinearPosition ButtonBase::GetZAlignment() const
{
	return mZAlignment;
}

void ButtonBase::SetZAlignment(ContentAlignment::LinearPosition zAlignment)
{
	mZAlignment = zAlignment;
	UpdateParts();
}

void ButtonBase::HandleTravelRatioChanged(double oldTravelRatio, double newTravelRatio)
{
}

void ButtonBase::HandlePressed()
{
}

void ButtonBase::HandleReleased()
{
}

void ButtonBase::HandleSizeChanged(const vec<double, 3> &oldSize, const vec<double, 3> &newSize)
{
	UpdateParts();
}

void ButtonBase::HandleThemeChanged()
{
	UpdateParts();
}

void ButtonBase::UpdateParts()
{
	mBlock->CancelAllGestures();

	auto &&theme = *GetTheme();
	double innerMargin2 = 2 * theme.GetButtonSlotInnerMargin();

	const auto &size = GetSize();
	vec<double, 3> slotSize = {{X(size), Y(size), theme.GetButtonSlotDepth()}};
	vec<double, 3> blockSize = {{X(slotSize) - innerMargin2, Y(slotSize) - innerMargin2, theme.GetButtonBlockDepth()}};
	const auto &slotSizeHalf = slotSize/2;

	double maxTravel = theme.GetButtonMaxTravel();
	double blockAndSlotDepth = Z(blockSize) + maxTravel;
	double blockAndSlotZ = ContentAlignment::GetZ(mZAlignment) * (Z(size) - blockAndSlotDepth)/2;

	double slotZ = blockAndSlotZ - blockAndSlotDepth/2 + Z(slotSizeHalf);

	mPlaneTop->SetPosition(0, Y(slotSizeHalf), slotZ);
	mPlaneTop->SetSize(XZ0(slotSize));

	mPlaneLeft->SetPosition(-X(slotSizeHalf), 0, slotZ);
	mPlaneLeft->SetSize(ZY0(slotSize));

	mPlaneRight->SetPosition(X(slotSizeHalf), 0, slotZ);
	mPlaneRight->SetSize(ZY0(slotSize));

	mPlaneBottom->SetPosition(0, -Y(slotSizeHalf), slotZ);
	mPlaneBottom->SetSize(XZ0(slotSize));

	mPlaneBack->SetPosition(0, 0, slotZ - Z(slotSizeHalf));
	mPlaneBack->SetSize(XY0(slotSize));

	double blockZ = blockAndSlotZ + blockAndSlotDepth/2 - Z(blockSize)/2;

	// HACK: Temporarily make block unusable while we mutate it's position and size.
	mBlock->SetMinZ(-numeric_limits<double>::infinity());
	mBlock->SetMaxZ(numeric_limits<double>::infinity());

	mBlock->SetPosition(0, 0, blockZ);
	mBlock->SetSize(blockSize);

	// Reenable Block
	mBlock->SetMinZ(blockZ - maxTravel);
	mBlock->SetMaxZ(blockZ);
}
