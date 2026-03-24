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

#define BOOST_BIND_NO_PLACEHOLDERS

#include "ButtonBase.hpp"

#include <cmath>
#include <functional>
#include <limits>

#include <boost/qvm/quat_operations.hpp>

#include "Kros/XrUi/detail/Theme.hpp"

using namespace std;
using namespace std::placeholders;

using namespace boost::qvm;
using namespace boost::units;

using namespace Kros::Utils;

using namespace Kros::XrUi;
using namespace Kros::XrUi::detail::Parts;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Gestures;
using namespace Kros::XrUi::Styling;
using namespace Kros::XrUi::Widgets;
using namespace Kros::XrUi::Widgets::detail;
using namespace Kros::XrUi::Widgets::Containers;

ButtonBase::ButtonBase() :
	Widget("Button Base"),
	mIsPressed(false),
	mBlock(AddChildUnowned(make_unique<ButtonBlock>())),
	mPlaneTop(AddChildUnowned(make_unique<Plane>(true))),
	mPlaneLeft(AddChildUnowned(make_unique<Plane>(true))),
	mPlaneRight(AddChildUnowned(make_unique<Plane>(true))),
	mPlaneBottom(AddChildUnowned(make_unique<Plane>(true))),
	mPlaneBack(AddChildUnowned(make_unique<Plane>(true))),
	mFaceWidgetContainer(AddChildUnowned(make_unique<FilledContainer>("Face Widget Container"))),
	mFaceWidget(nullptr)
{
	mBlock->SetSpecifiedStyle
	(
		StyleBlock
		{
			ModelStyleSpec::Inherit
		}
	);

	const double tauDiv4 = acos(0.0);

	mPlaneTop->SetOrientation(rotx_quat(tauDiv4));
	mPlaneLeft->SetOrientation(roty_quat(tauDiv4));
	mPlaneRight->SetOrientation(roty_quat(-tauDiv4));
	mPlaneBottom->SetOrientation(rotx_quat(-tauDiv4));

	mBlockPoseChangedConnection = mBlock->AddPoseChangedHandler(bind(&ButtonBase::HandleBlockPoseChanged, this, _1, _2));

	mFaceWidgetContainer->SetSpecifiedStyle(StyleBlock { LayoutStyleSpec { SizeSpec::Auto, BoxThicknessSpec::Zero, BoxThicknessSpec::Zero } });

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

	mBlock->SetMaxZ(mBlock->GetMinZ() + GetEffectiveStyle().Buttons.Travel);
	UpdateParts(false);
}

ButtonBase::ButtonBase(shared_ptr<Widget> faceWidget) :
	ButtonBase()
{
	SetFaceWidget(move(faceWidget));
}

ButtonBase::ButtonBase(unique_ptr<Widget> faceWidget) :
	ButtonBase()
{
	SetFaceWidget(move(faceWidget));
}

void ButtonBase::SetFaceWidget(Widget *faceWidget)
{
	if (mFaceWidget)
	{
		mFaceWidgetContainer->RemoveWidget(mFaceWidget);
		mFaceWidget = nullptr;
	}

	mFaceWidget = faceWidget;

	if (mFaceWidget)
		mFaceWidgetContainer->AddWidget(mFaceWidget);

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

void ButtonBase::SetFaceWidget(unique_ptr<Widget> faceWidget)
{
	SetFaceWidget(shared_ptr<Widget>(move(faceWidget)));
}

void ButtonBase::HandleEffectiveStyleChanged(const Style &oldStyle, const Style &newStyle)
{
	const auto &newButtonStyle = newStyle.Buttons;

	bool zChanged = false;

	if (oldStyle.Buttons.Travel != newButtonStyle.Travel)
	{
		mBlock->SetMaxZ(mBlock->GetMinZ() + newButtonStyle.Travel);
	}

	zChanged |= (oldStyle.Buttons.MaxTravel != newButtonStyle.MaxTravel);

	if (newButtonStyle.MaxTravel < newButtonStyle.Travel)
		throw logic_error("Travel can not be greater than Max Travel.");

	zChanged |= (oldStyle.Buttons.BlockDepth != newButtonStyle.BlockDepth);

	UpdateParts(zChanged);
	UpdateSizeConstraints();

	const auto slotMaterial = newButtonStyle.SlotMaterial;

	mPlaneTop->SetMaterial(slotMaterial);
	mPlaneLeft->SetMaterial(slotMaterial);
	mPlaneRight->SetMaterial(slotMaterial);
	mPlaneBottom->SetMaterial(slotMaterial);
	mPlaneBack->SetMaterial(slotMaterial);
}

void ButtonBase::HandleTraveledRatioChanged(double oldTraveledRatio, double newTraveledRatio)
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
	UpdateSizeConstraints();
}

void ButtonBase::HandleBlockPoseChanged(const Pose &oldPose, const Pose &newPose)
{
	const auto minZ = mBlock->GetMinZ();
	const auto maxZ = mBlock->GetMaxZ();
	const auto travel = maxZ - minZ;
	const double oldRatio = (maxZ - Z(oldPose.Position))/travel;
	const double newRatio = (maxZ - Z(newPose.Position))/travel;

	UpdateFaceWidgetPose();

	// Becasue an event handler could destroy this button, we invoke the events last.
	// TODO: What if mTraveledRatioChanged destroys this button and mIsPressed occurs?

	HandleTraveledRatioChanged(oldRatio, newRatio);
	mTraveledRatioChanged(oldRatio, newRatio);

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
	// TODO: Allow all Entities to SetArrangementSize of children, not just Containers.
	const auto blockSize = mBlock->GetSize();
	SetArrangementSize(mFaceWidgetContainer.get(), { X(blockSize), Y(blockSize), Z(mFaceWidgetContainer->GetPreferredArrangementSize()) });
}

void ButtonBase::UpdateParts(bool cancelPush)
{
	if (cancelPush)
		mBlock->CancelAllGestures();

	const auto &buttonStyle = GetEffectiveStyle().Buttons;
	const auto slotPadding2 = 2 * buttonStyle.SlotPadding;

	const auto &size = GetSize();
	const vec<Length, 3> slotSize = { X(size), Y(size), buttonStyle.SlotDepth };
	const vec<Length, 3> blockSize = { X(slotSize) - X(slotPadding2), Y(slotSize) - Y(slotPadding2), buttonStyle.BlockDepth };
	const auto &slotSizeHalf = slotSize/2;

	const auto maxTravel = buttonStyle.MaxTravel;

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

	auto blockZ = slotZ - Z(slotSizeHalf) + Z(blockSize)/2 + maxTravel;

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
		mBlock->SetMinZ(blockZ - maxTravel);
		mBlock->SetMaxZ(blockZ + (buttonStyle.Travel - maxTravel));
	}
}

void ButtonBase::UpdateSizeConstraints()
{
	const auto infLength =
		numeric_limits<double>::infinity() * si::meters;

	auto &&theme = GetTheme();
	const auto &buttonStyle = GetEffectiveStyle().Buttons;
	auto preferredDepth = buttonStyle.BlockDepth + buttonStyle.MaxTravel;
	const auto preferredThickness = theme->GetButtonMinimumThickness();
	const auto slotPadding2 = 2 * buttonStyle.SlotPadding;

	SizeConstraints sizeConstraints;

	// TODO: Remove if check and else block.
	if (mFaceWidget)
	{
		const auto faceWidgetContainerMinSize = mFaceWidgetContainer->GetMinimumSize();
		const auto faceWidgetContainerPrfSize = mFaceWidgetContainer->GetPreferredSize();

		preferredDepth += Z(faceWidgetContainerPrfSize);
		preferredDepth = max(buttonStyle.SlotDepth, preferredDepth);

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
		preferredDepth = max(buttonStyle.SlotDepth, preferredDepth);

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
