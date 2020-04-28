#define BOOST_BIND_NO_PLACEHOLDERS

#include "ButtonBase.hpp"

#include <cmath>
#include <functional>
#include <limits>

#include <boost/qvm/quat_operations.hpp>

#include "Unicorn/Xr/detail/Theme.hpp"

using namespace std;
using namespace std::placeholders;

using namespace boost::qvm;
using namespace boost::units;

using namespace Unicorn::Utils;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::detail::Parts;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Gestures;
using namespace Unicorn::Xr::Styling;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::detail;
using namespace Unicorn::Xr::Widgets::Containers;

ButtonBase::ButtonBase() :
	Widget("Button Base"),
	mIsPressed(false),
	mCurrentMaxTravel(GetTheme()->GetButtonMaxTravel()),
	mMaxMaxTravel(GetTheme()->GetButtonMaxTravel()),
	mBlock(AddChildUnowned(make_unique<ButtonBlock>())),
	mPlaneTop(AddChildUnowned(make_unique<Plane>(true))),
	mPlaneLeft(AddChildUnowned(make_unique<Plane>(true))),
	mPlaneRight(AddChildUnowned(make_unique<Plane>(true))),
	mPlaneBottom(AddChildUnowned(make_unique<Plane>(true))),
	mPlaneBack(AddChildUnowned(make_unique<Plane>(true))),
	mFaceWidgetContainer(AddChildUnowned(make_unique<FilledContainer>("Face Widget Container"))),
	mFaceWidget(nullptr)
{
	double tauDiv4 = acos(0.0);

	mPlaneTop->SetOrientation(rotx_quat(tauDiv4));
	mPlaneLeft->SetOrientation(roty_quat(tauDiv4));
	mPlaneRight->SetOrientation(roty_quat(-tauDiv4));
	mPlaneBottom->SetOrientation(rotx_quat(-tauDiv4));

	mBlockPoseChangedConnection = mBlock->AddPoseChangedHandler(bind(&ButtonBase::HandleBlockPoseChanged, this, _1, _2));

	mFaceWidgetSizeConstraintsChangedConnection =
		mFaceWidgetContainer->AddSizeConstraintsChangedHandler
		(
			[this](auto &&o, auto &&n)
			{
				UpdateFaceWidgetSize();
				UpdateSizeConstraints();
			}
		);

	mFaceWidgetSizeChangedConnection =
		mFaceWidgetContainer->AddSizeChangedHandler
		(
			[this](auto &&o, auto &&n)
			{
				UpdateFaceWidgetPose();
			}
		);

}

void ButtonBase::SetFaceWidget(Widget *faceWidget)
{
	if (mFaceWidget)
	{
		mFaceWidgetContainer->RemoveWidget(mFaceWidget);
		mFaceWidget = nullptr;
	}

	mFaceWidget = faceWidget;

	if (faceWidget)
		mFaceWidgetContainer->AddWidget(faceWidget);

	UpdateFaceWidgetPose();
	UpdateFaceWidgetSize();
	UpdateSizeConstraints();
}

void ButtonBase::SetFaceWidget(shared_ptr<Widget> faceWidget)
{
	if (mFaceWidget)
	{
		mFaceWidgetContainer->RemoveWidget(mFaceWidget);
		mFaceWidget = nullptr;
	}

	mFaceWidget = faceWidget.get();

	if (faceWidget)
		mFaceWidgetContainer->AddWidget(faceWidget);

	UpdateFaceWidgetPose();
	UpdateFaceWidgetSize();
	UpdateSizeConstraints();
}

Length ButtonBase::GetCurrentMaxTravel() const
{
	return mCurrentMaxTravel;
}

void ButtonBase::SetCurrentMaxTravel(Length currentMaxTravel)
{
	// TODO: Constrain with mMaxMaxTravel.
	mCurrentMaxTravel = currentMaxTravel;
	mBlock->SetMaxZ(mBlock->GetMinZ() + mCurrentMaxTravel);
}

Length ButtonBase::GetMaxMaxTravel() const
{
	return mMaxMaxTravel;
}

void ButtonBase::SetMaxMaxTravel(Length maxMaxTravel)
{
	mMaxMaxTravel = maxMaxTravel;

	if (mMaxMaxTravel < mCurrentMaxTravel)
		SetCurrentMaxTravel(mMaxMaxTravel);

	UpdateParts(true);
	UpdateSizeConstraints();
}

void ButtonBase::HandleEffectiveStyleChanged(const Style &oldStyle, const Style &newStyle)
{
	mBlock->SetSpecifiedStyle
	(
		StyleBlock
		{
			newStyle.Model
		}
	);

	UpdateParts(true);
	UpdateSizeConstraints();

	const auto slotMaterial = newStyle.Buttons.SlotMaterial;

	mPlaneTop->SetMaterial(slotMaterial);
	mPlaneLeft->SetMaterial(slotMaterial);
	mPlaneRight->SetMaterial(slotMaterial);
	mPlaneBottom->SetMaterial(slotMaterial);
	mPlaneBack->SetMaterial(slotMaterial);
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

void ButtonBase::HandleSizeChanged(const Size &oldSize, const Size &newSize)
{
	UpdateParts(Z(oldSize) != Z(newSize));
}

void ButtonBase::HandleThemeChanged()
{
	UpdateParts(true);
	UpdateSizeConstraints();
}

void ButtonBase::HandleBlockPoseChanged(const Pose &oldPose, const Pose &newPose)
{
	const auto minZ = mBlock->GetMinZ();
	const auto maxZ = mBlock->GetMaxZ();
	const auto maxTravel = maxZ - minZ;
	const double oldRatio = (maxZ - Z(oldPose.Position))/maxTravel;
	const double newRatio = (maxZ - Z(newPose.Position))/maxTravel;

	UpdateFaceWidgetPose();

	// Becasue an event handler could destroy this button, we invoke the events last.
	// TODO: What if mTravelRatioChanged destroys this button and mIsPressed occurs?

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
}

void ButtonBase::UpdateFaceWidgetPose()
{
	mFaceWidgetContainer->SetPose
	(
		Pose(mBlock->GetPosition() + _00Z(mBlock->GetSize())/2 + _00Z(mFaceWidgetContainer->GetSize())/2)
	);
}

void ButtonBase::UpdateFaceWidgetSize()
{
	mFaceWidgetContainer->SetSize(XY0(mBlock->GetSize()) + _00Z(mFaceWidgetContainer->GetPreferredSize()));
}

void ButtonBase::UpdateParts(bool cancelPush)
{
	if (cancelPush)
		mBlock->CancelAllGestures();

	auto &&theme = *GetTheme();
	const auto &style = GetEffectiveStyle();
	const auto slotPadding2 = 2 * style.Buttons.SlotPadding;

	const auto &size = GetSize();
	const vec<Length, 3> slotSize = { X(size), Y(size), style.Buttons.SlotDepth };
	const vec<Length, 3> blockSize = { X(slotSize) - X(slotPadding2), Y(slotSize) - Y(slotPadding2), theme.GetButtonBlockDepth() };
	const auto &slotSizeHalf = slotSize/2;

	auto slotZ = -Z(size)/2 + Z(slotSizeHalf);

	mPlaneTop->SetPosition(0, Y(slotSizeHalf), slotZ);
	mPlaneTop->SetSize(XZ(slotSize));

	mPlaneLeft->SetPosition(-X(slotSizeHalf), 0, slotZ);
	mPlaneLeft->SetSize(ZY(slotSize));

	mPlaneRight->SetPosition(X(slotSizeHalf), 0, slotZ);
	mPlaneRight->SetSize(ZY(slotSize));

	mPlaneBottom->SetPosition(0, -Y(slotSizeHalf), slotZ);
	mPlaneBottom->SetSize(XZ(slotSize));

	mPlaneBack->SetPosition(0, 0, slotZ - Z(slotSizeHalf));
	mPlaneBack->SetSize(XY(slotSize));

	auto blockZ = slotZ - Z(slotSizeHalf) + Z(blockSize)/2 + mMaxMaxTravel;

	// HACK: Temporarily make block unusable while we mutate it's position and size.
	if (cancelPush)
	{
		mBlock->SetMinZ(-numeric_limits<double>::infinity() * si::meters);
		mBlock->SetMaxZ(numeric_limits<double>::infinity() * si::meters);
		mBlock->SetPosition(0, 0, blockZ);
	}

	mBlock->SetSize(blockSize);
	UpdateFaceWidgetSize();

	if (cancelPush)
	{
		// Reenable Block
		mBlock->SetMinZ(blockZ - mMaxMaxTravel);
		mBlock->SetMaxZ(blockZ + (mCurrentMaxTravel - mMaxMaxTravel));
	}
}

void ButtonBase::UpdateSizeConstraints()
{
	const auto infLength =
		numeric_limits<double>::infinity() * si::meters;

	auto &&theme = GetTheme();
	const auto &style = GetEffectiveStyle();
	auto preferredDepth = theme->GetButtonBlockDepth() + mMaxMaxTravel;
	const auto preferredThickness = theme->GetButtonMinimumThickness();
	const auto slotPadding2 = 2 * style.Buttons.SlotPadding;

	SizeConstraints sizeConstraints;

	// TODO: Remove if check and else block.
	if (mFaceWidget)
	{
		const auto faceWidgetContainerMinSize = mFaceWidgetContainer->GetMinimumSize();
		const auto faceWidgetContainerPrfSize = mFaceWidgetContainer->GetPreferredSize();

		preferredDepth += Z(faceWidgetContainerPrfSize);
		preferredDepth = max(style.Buttons.SlotDepth, preferredDepth);

		sizeConstraints.Minimum =
			{
				X(faceWidgetContainerMinSize) + X(slotPadding2),
				Y(faceWidgetContainerMinSize) + Y(slotPadding2),
				preferredDepth
			};
		sizeConstraints.Maximum = { infLength, infLength, preferredDepth };
		sizeConstraints.Preferred =
			{
				max(X(faceWidgetContainerPrfSize) + X(slotPadding2), preferredThickness),
				max(Y(faceWidgetContainerPrfSize) + Y(slotPadding2), preferredThickness),
				preferredDepth
			};
	}
	else
	{
		preferredDepth = max(style.Buttons.SlotDepth, preferredDepth);

		sizeConstraints.Minimum = { X(slotPadding2), Y(slotPadding2), preferredDepth };
		sizeConstraints.Maximum = { infLength, infLength, preferredDepth };

		sizeConstraints.Preferred =
			{
				preferredThickness,
				preferredThickness,
				preferredDepth
			};
	}

	SetSizeConstraints(sizeConstraints);
}
