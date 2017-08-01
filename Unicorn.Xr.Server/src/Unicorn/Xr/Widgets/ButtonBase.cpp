#define BOOST_BIND_NO_PLACEHOLDERS

#include "ButtonBase.hpp"

#include <cmath>
#include <functional>
#include <limits>

#include <boost/qvm/quat_operations.hpp>

#include "detail/ButtonBlock.hpp"

#include "Unicorn/Xr/detail/Theme.hpp"
#include "Unicorn/Xr/Parts/Plane.hpp"

using namespace std;
using namespace std::placeholders;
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
	mZAlignment(ContentLinearPosition::End),
	mIsAutoSizedArea(false),
	mIsAutoSizedDepth(true),
	mBlock(AddChild(yield_shared(new ButtonBlock()))),
	mPlaneTop(AddChild(yield_shared(new Plane(true)))),
	mPlaneLeft(AddChild(yield_shared(new Plane(true)))),
	mPlaneRight(AddChild(yield_shared(new Plane(true)))),
	mPlaneBottom(AddChild(yield_shared(new Plane(true)))),
	mPlaneBack(AddChild(yield_shared(new Plane(true))))
{
	UpdateAutoSizing();

	double tauDiv4 = acos(0.0);

	mPlaneTop->SetOrientation(rotx_quat(tauDiv4));
	mPlaneLeft->SetOrientation(roty_quat(tauDiv4));
	mPlaneRight->SetOrientation(roty_quat(-tauDiv4));
	mPlaneBottom->SetOrientation(rotx_quat(-tauDiv4));

	mBlockPoseChangedConnection = mBlock->AddPoseChangedHandler(bind(&ButtonBase::HandleBlockPoseChanged, this, _1, _2));

	SetSize({{0.1, 0.1, 0.1}});
}

ContentLinearPosition ButtonBase::GetZAlignment() const
{
	return mZAlignment;
}

void ButtonBase::SetZAlignment(ContentLinearPosition zAlignment)
{
	mZAlignment = zAlignment;
	UpdateParts(true);
}

bool ButtonBase::GetIsAutoSizedArea() const
{
	return mIsAutoSizedArea;
}

void ButtonBase::SetIsAutoSizedArea(bool autoSizedArea)
{
	mIsAutoSizedArea = autoSizedArea;
	UpdateAutoSizing();
}

bool ButtonBase::GetIsAutoSizedDepth() const
{
	return mIsAutoSizedDepth;
}

void ButtonBase::SetIsAutoSizedDepth(bool autoSizedDepth)
{
	mIsAutoSizedDepth = autoSizedDepth;
	UpdateAutoSizing();
}

void ButtonBase::SetFaceWidget(const shared_ptr<Widget> &faceWidget)
{
	if (mFaceWidget)
	{
		mFaceWidgetSizeChangedConnection.disconnect();
		RemoveChild(mFaceWidget);
		mFaceWidget = nullptr;
	}

	mFaceWidget = faceWidget;

	if (mFaceWidget)
	{
		AddChild(mFaceWidget);
		mFaceWidgetSizeChangedConnection = mFaceWidget->AddSizeChangedHandler(bind(&ButtonBase::UpdateFaceWidget, this));
	}

	UpdateFaceWidget();
}

bool ButtonBase::GetIsHighlighted() const
{
	return mBlock->GetHighlighted();
}

void ButtonBase::SetIsHighlighted(bool isHighlighted)
{
	mBlock->SetHighlighted(isHighlighted);
}

double ButtonBase::GetMaxTravel() const
{
	return mMaxTravel;
}

void ButtonBase::SetMaxTravel(double maxTravel)
{
	mMaxTravel = maxTravel;
	mBlock->SetMaxZ(mBlock->GetMinZ() + mMaxTravel);
}

void ButtonBase::HandleFlowChanged(const ContentFlow &oldFlow, const ContentFlow &newFlow)
{
	UpdatePreferredSize();
	UpdateAutoSizing();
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
	UpdateParts(Z(oldSize) != Z(newSize));
}

void ButtonBase::HandleThemeChanged()
{
	UpdateParts(true);
	UpdatePreferredSize();
}

void ButtonBase::HandleBlockPoseChanged(const Pose &oldPose, const Pose &newPose)
{
	double minZ = mBlock->GetMinZ();
	double maxZ = mBlock->GetMaxZ();
	double maxTravel = maxZ - minZ;
	double oldRatio = (maxZ - Z(oldPose.Position))/maxTravel;
	double newRatio = (maxZ - Z(newPose.Position))/maxTravel;

	HandleTravelRatioChanged(oldRatio, newRatio);
	mTravelRatioChanged(oldRatio, newRatio);

	if (mIsPressed && newRatio <= 0)
	{
		mIsPressed = false;
		HandleReleased();
		mReleased();
	}
	else if (!mIsPressed && newRatio >= 1)
	{
		mIsPressed = true;
		HandlePressed();
		mPressed();
	}

	UpdateFaceWidgetPose();
}

void ButtonBase::UpdateFaceWidget()
{
	UpdateFaceWidgetPose();
	UpdatePreferredSize();
}

void ButtonBase::UpdateFaceWidgetPose()
{
	if (mFaceWidget)
		mFaceWidget->SetPose(mBlock->GetPosition() + _00Z(mBlock->GetSize())/2 + _00Z(mFaceWidget->GetSize())/2);
}

void ButtonBase::UpdateParts(bool cancelPush)
{
	if (cancelPush)
		mBlock->CancelAllGestures();

	auto &&theme = *GetTheme();
	double innerMargin2 = 2 * theme.GetButtonSlotInnerMargin();

	const auto &size = GetSize();
	vec<double, 3> slotSize = {{X(size), Y(size), theme.GetButtonSlotDepth()}};
	vec<double, 3> blockSize = {{X(slotSize) - innerMargin2, Y(slotSize) - innerMargin2, theme.GetButtonBlockDepth()}};
	const auto &slotSizeHalf = slotSize/2;

	double maxTravel = mMaxTravel;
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
	if (cancelPush)
	{
		mBlock->SetMinZ(-numeric_limits<double>::infinity());
		mBlock->SetMaxZ(numeric_limits<double>::infinity());
		mBlock->SetPosition(0, 0, blockZ);
	}

	mBlock->SetSize(blockSize);

	if (cancelPush)
	{
		// Reenable Block
		mBlock->SetMinZ(blockZ - maxTravel);
		mBlock->SetMaxZ(blockZ);
	}
}

void ButtonBase::UpdatePreferredSize()
{
	auto &&theme = GetTheme();
	double preferredDepth = theme->GetButtonBlockDepth() + theme->GetButtonMaxTravel();
	const double preferredThickness = theme->GetButtonMinimumThickness();

	if (mFaceWidget)
	{
		const auto buttonSlotPadding = theme->GetButtonSlotInnerMargin();
		const auto faceWidgetSize = mFaceWidget->GetSize() + vec<double, 3>{buttonSlotPadding, buttonSlotPadding, buttonSlotPadding};
		preferredDepth += Z(faceWidgetSize);

		switch (GetFlow().Orientation)
		{
			case ContentOrientation::Horizontal:
			default:
				SetPreferredSize
				(
					max(X(faceWidgetSize), 4 * preferredThickness),
					max(Y(faceWidgetSize), preferredThickness),
					preferredDepth
				);
				break;
			case ContentOrientation::Vertical:
				SetPreferredSize
				(
					max(X(faceWidgetSize), preferredThickness),
					max(Y(faceWidgetSize), 4 * preferredThickness),
					preferredDepth
				);
				break;
		}
	}
	else
	{
		switch (GetFlow().Orientation)
		{
			case ContentOrientation::Horizontal:
			default:
				SetPreferredSize
				(
					4 * preferredThickness,
					preferredThickness,
					preferredDepth
				);
				break;
			case ContentOrientation::Vertical:
				SetPreferredSize
				(
					preferredThickness,
					4 * preferredThickness,
					preferredDepth
				);
				break;
		}
	}
}

void ButtonBase::UpdateAutoSizing()
{
	switch (GetFlow().Orientation)
	{
		case ContentOrientation::Horizontal:
		default:
			SetAutoSizing(false, mIsAutoSizedArea, mIsAutoSizedDepth);
			break;
		case ContentOrientation::Vertical:
			SetAutoSizing(mIsAutoSizedArea, false, mIsAutoSizedDepth);
			break;
	}
}
