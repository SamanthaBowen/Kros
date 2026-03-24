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

#include "Widget.hpp"

#include <limits>
#include <stdexcept>
#include <utility>

#include <boost/algorithm/clamp.hpp>

#include "Kros/XrUi/Gestures/Pointing.hpp"
#include "Kros/XrUi/Gestures/Touch.hpp"

#include "Kros/XrUi/Reference/MeasurementUnits.hpp"

using namespace std;

using boost::algorithm::clamp;
using namespace boost::qvm;
using namespace boost::signals2;

using namespace Kros::Utils;
using namespace Kros::Utils::Text;

using namespace Kros::XrUi;
using namespace Kros::XrUi::detail::Parts;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Gestures;
using namespace Kros::XrUi::Reference;
using namespace Kros::XrUi::Scenes;
using namespace Kros::XrUi::Styling;
using namespace Kros::XrUi::Widgets;
using namespace Kros::XrUi::Widgets::Containers;

Widget::Widget() :
	Widget("Unnamed Widget")
{
}

namespace
{
	constexpr auto inf = numeric_limits<double>::infinity();
}

Widget::Widget(const utf8 &name) :
	Widget(utf8(name))
{
}

Widget::Widget(utf8 &&name) :
	UiElement(move(name)),
	mSize({0, 0, 0}),
	mSizeConstraints
	(
		{ 0*cm, 0*cm, 0*cm },
		{ 4*cm, 4*cm, 4*cm },
		{ inf*m, inf*m, inf*m }
	),
	mStyleBeingDraggedSwitch(CreateStylePseudoTagSwitch(StylePseudoTag::BeingDragged)),
	mBoxing(this)
{
	AddProtrudingChild(&mBoxing);

	UiElement::SetGestureBoundingBox(Box(Pose(), mSize));

	mIsPresentedEffectiveChangedConnection =
		AddEffectiveIsPresentedChangedHandler
		(
			[this](const auto newIsPresented)
			{
				if (newIsPresented)
				{
					OnArrangementSemiresolvedSizeChanged
					(
						SizeSemiresolved::Zero,
						GetSemiresolvedArrangementSize()
					);
				}
				else
				{
					OnArrangementSemiresolvedSizeChanged
					(
						GetEffectiveStyle().Layout.GetSemiresolvedArrangementSize(GetPreferredSize()),
						SizeSemiresolved::Zero
					);
				}
			}
		);

	mStyleEffectiveChangedConnection =
		AddEffectiveStyleChangedHandler
		(
			[this](const auto &o, const auto &n)
			{
				// TODO: Update Debug Size Box with debug-sizebox-material property

				const auto &arrangementThickness = GetEffectiveStyle().Layout.GetArrangementBoxThickness();
				
				mBoxing.SetPose(-arrangementThickness.GetCenterDelta());

				if (mDebugArrangementBox)
					mDebugArrangementBox->SetPose(-arrangementThickness.GetCenterDelta());

				if (dynamic_cast<const Widget *>(GetParent()) == nullptr)
					UpdateSelfLayoutSize();
				else
				{
					const auto arrangementSizeDelta = arrangementThickness.GetSizeDelta();
					const auto oldSize = exchange(mSize, mArrangementBox.Size - arrangementSizeDelta);
					OnSizeChanged(oldSize, mSize);
				}

				const auto sizeConstraints = GetSizeConstraints();
				const auto preferredSize = sizeConstraints.Preferred;
				
				if (GetEffectiveIsPresented())
				{
					OnArrangementSemiresolvedSizeChanged
					(
						o.Layout.GetSemiresolvedArrangementSize(preferredSize),
						n.Layout.GetSemiresolvedArrangementSize(preferredSize)
					);
				}

				mArrangementSizeConstraintsChanged
				(
					sizeConstraints + o.Layout.GetArrangementSizeDelta(),
					sizeConstraints + n.Layout.GetArrangementSizeDelta()
				);
			}
		);

	mBoxingGrabbedConnection =
		mBoxing.AddGrabbedChangedHandler
		(
			[this](const auto n)
			{
				mStyleBeingDraggedSwitch.Set(n);
			}
		);
}

Widget::~Widget()
{
	if (const auto container = GetContainer())
		container->RemoveWidget(this);
}

Container *Widget::GetContainer()
{
	const auto container = dynamic_cast<Container*>(GetParent());

	if (container and container->mWidgetInfos.count(this))
		return container;
	else
		return nullptr;
}

const Container *Widget::GetContainer() const
{
	const auto container = dynamic_cast<const Container*>(GetParent());

	if (container and container->mWidgetInfos.count(const_cast<Widget *>(this)))
		return container;
	else
		return nullptr;
}

void Widget::SetPose(Pose pose)
{
	if (auto container = GetContainer())
	{
		const auto movable = container->GetWidgetProgrammerMovable(this);

		if (!movable)
			throw logic_error("Widget's Container does not allow moving of Widget.");
	}

	SetArrangementPoseInternal(pose.OffsetBy(-GetEffectiveStyle().Layout.GetArrangementBoxThickness().GetCenterDelta()));
}

void Widget::SetAbsoluteOrientation(quat<double> orientation)
{
	if (auto parent = GetParent())
		SetOrientation(inverse(parent->GetAbsoluteOrientation()) * orientation);
	else
		SetOrientation(orientation);
}

namespace
{
	inline vec<Length, 3> Clamp(const vec<Length, 3> &size, const vec<Length, 3> &minSize, const vec<Length, 3> &maxSize)
	{
		vec<Length, 3> clamped;
		
		X(clamped) = clamp(X(size), X(minSize), X(maxSize));
		Y(clamped) = clamp(Y(size), Y(minSize), Y(maxSize));
		Z(clamped) = clamp(Z(size), Z(minSize), Z(maxSize));
		
		return clamped;
	}
}

void Widget::OnSizeChanged(vec<Length, 3> oldSize, vec<Length, 3> newSize)
{
	if (oldSize != newSize)
	{
		UiElement::SetGestureBoundingBox(Box(Pose(), mSize));

		if (mDebugSizeBox)
			mDebugSizeBox->SetSize(mSize);

		HandleSizeChanged(oldSize, mSize);
		mSizeChanged(oldSize, mSize);
	}
}

namespace
{
	void CheckSize(vec<Length, 3> size)
	{
		if
		(
			(isinf(X(size)) != isinf(Y(size))) or
			(isinf(X(size)) != isinf(Z(size)))
		)
			throw invalid_argument("Partially infinite sizes are not allowed.");

		if
		(
			isnan(X(size).value()) or
			isnan(Y(size).value()) or
			isnan(Z(size).value())
		)
			throw invalid_argument("Size can not have a nonnumber (i.e. NaN) component.");
	}
}

void Widget::SetArrangementBoxInternal(const Box &box)
{
	CheckSize(box.Size);

	const auto oldArrangementBox = exchange(mArrangementBox, box);

	if (GetEffectiveIsPresented())
	{
		const auto &arrangementThickness = GetEffectiveStyle().Layout.GetArrangementBoxThickness();
		const auto arrangementSizeDelta = arrangementThickness.GetSizeDelta();

		// Clamp arrangement box size.
		const auto arrangementSizeMinimum = mSizeConstraints.Minimum + arrangementSizeDelta;
		const auto arrangementSizeMaximum = mSizeConstraints.Maximum + arrangementSizeDelta;
		mArrangementBox.Size = Clamp(mArrangementBox.Size, arrangementSizeMinimum, arrangementSizeMaximum);

		const auto oldSize = exchange(mSize, box.Size - arrangementSizeDelta);

		// Apply center offset caused by margin, framing, and padding.
		Entity::SetPose(box.Pose.OffsetBy(arrangementThickness.GetCenterDelta()));

		OnSizeChanged(oldSize, mSize);
	}
	else
	{
		const auto oldSize = exchange(mSize, box.Size);

		Entity::SetPose(box.Pose);

		OnSizeChanged(oldSize, mSize);
	}

	OnArrangementBoxChanged(oldArrangementBox, mArrangementBox);
}

void Widget::SetArrangementPoseInternal(Pose pose)
{
	const auto oldArrangementBox = exchange(mArrangementBox, Box(pose, mArrangementBox.Size));
	const auto &arrangementThickness = GetEffectiveStyle().Layout.GetArrangementBoxThickness();

	Entity::SetPose(pose.OffsetBy(arrangementThickness.GetCenterDelta()));

	OnArrangementBoxChanged(oldArrangementBox, mArrangementBox);
}

Pose Widget::GetArrangementAbsolutePose() const
{
	if (mParent)
		return mParent->GetAbsolutePose().OffsetBy(mArrangementBox.Pose);
	else
		return mArrangementBox.Pose;
}

void Widget::SetArrangementAbsolutePoseInternal(Pose pose)
{
	if (mParent)
		return SetArrangementPoseInternal(pose.RelativeTo(mParent->GetAbsolutePose()));
	else
		return SetArrangementPoseInternal(pose);
}

void Widget::SetArrangementSizeInternal(vec<Length, 3> arrangementSize)
{
	CheckSize(arrangementSize);

	const auto oldArrangementBox = exchange(mArrangementBox, Box(mArrangementBox.Pose, arrangementSize));

	if (GetEffectiveIsPresented())
	{
		const auto &arrangementThickness = GetEffectiveStyle().Layout.GetArrangementBoxThickness();
		const auto arrangementSizeDelta = arrangementThickness.GetSizeDelta();

		// Clamp arrangement box size.
		const auto arrangementSizeMinimum = mSizeConstraints.Minimum + arrangementSizeDelta;
		const auto arrangementSizeMaximum = mSizeConstraints.Maximum + arrangementSizeDelta;
		mArrangementBox.Size = Clamp(mArrangementBox.Size, arrangementSizeMinimum, arrangementSizeMaximum);

		const auto oldSize = exchange(mSize, arrangementSize - arrangementSizeDelta);
		OnSizeChanged(oldSize, mSize);
	}
	else
	{
		const auto oldSize = exchange(mSize, arrangementSize);
		OnSizeChanged(oldSize, mSize);
	}

	OnArrangementBoxChanged(oldArrangementBox, mArrangementBox);
}

void Widget::OnArrangementBoxChanged(const Box &oldBox, const Box &newBox)
{
	if (mDebugArrangementBox)
		mDebugArrangementBox->SetSize(newBox.Size);

	mBoxing.SetSize(newBox.Size);
	mArrangementBoxChanged(oldBox, newBox);
}

vec<Length, 3> Widget::GetPreferredArrangementSize() const
{
	return GetPreferredSize() + GetEffectiveStyle().Layout.GetArrangementSizeDelta();
}

void Widget::SetSizeConstraints(const SizeConstraints &sizeConstraints)
{
	SizeConstraints newSizeConstraints = sizeConstraints;

	newSizeConstraints.Preferred = Clamp(newSizeConstraints.Preferred, newSizeConstraints.Minimum, newSizeConstraints.Maximum);

	SizeConstraints oldSizeConstraints = exchange(mSizeConstraints, newSizeConstraints);

	if (mDebugSizeMinimumBox)
		mDebugSizeMinimumBox->SetSize(GetMinimumSize());

	// TODO: Use Style to directly set Size if no container.

	OnPreferredSizeChanged(oldSizeConstraints.Preferred, GetPreferredSize());

	mSizeMinimumChanged(oldSizeConstraints.Minimum, GetMinimumSize());
	mSizeMaximumChanged(oldSizeConstraints.Maximum, GetMaximumSize());

	OnSizeConstraintsChanged
	(
		oldSizeConstraints,
		mSizeConstraints
	);

	const auto &layoutStyle = GetEffectiveStyle().Layout;

	OnArrangementSemiresolvedSizeChanged
	(
		layoutStyle.GetSemiresolvedArrangementSize(oldSizeConstraints.Preferred),
		layoutStyle.GetSemiresolvedArrangementSize(GetPreferredSize())
	);
}

void Widget::SetMinimumSize(const vec<Length, 3> &minimumSize)
{
	const auto oldSizeMinimum = exchange(mSizeConstraints.Minimum, minimumSize);

	if (mDebugSizeMinimumBox)
		mDebugSizeMinimumBox->SetSize(GetMinimumSize());

	mSizeMinimumChanged(oldSizeMinimum, GetMinimumSize());

	OnSizeConstraintsChanged
	(
		SizeConstraints(oldSizeMinimum, GetPreferredSize(), GetMaximumSize()),
		mSizeConstraints
	);
}

void Widget::SetMaximumSize(const vec<Length, 3> &maximumSize)
{
	const auto oldSizeMaximum = exchange(mSizeConstraints.Maximum, maximumSize);

	mSizeMaximumChanged(oldSizeMaximum, GetMaximumSize());

	OnSizeConstraintsChanged
	(
		SizeConstraints(GetMinimumSize(), GetPreferredSize(), oldSizeMaximum),
		mSizeConstraints
	);
}

void Widget::SetPreferredSize(const vec<Length, 3> &preferredSize)
{
	const auto oldSizePreferred = exchange(mSizeConstraints.Preferred, preferredSize);

	OnPreferredSizeChanged(oldSizePreferred, GetPreferredSize());

	OnSizeConstraintsChanged
	(
		SizeConstraints(GetMinimumSize(), oldSizePreferred, GetMaximumSize()),
		mSizeConstraints
	);

	const auto &layoutStyle = GetEffectiveStyle().Layout;
	
	OnArrangementSemiresolvedSizeChanged
	(
		layoutStyle.GetSemiresolvedArrangementSize(oldSizePreferred),
		layoutStyle.GetSemiresolvedArrangementSize(GetPreferredSize())
	);
}

void Widget::OnSizeConstraintsChanged(const SizeConstraints &oldSizeConstraints, const SizeConstraints &newSizeConstraints)
{
	mSizeConstraintsChanged(oldSizeConstraints, newSizeConstraints);

	const auto arrangementSizeDelta = GetEffectiveStyle().Layout.GetArrangementSizeDelta();
	mArrangementSizeConstraintsChanged(oldSizeConstraints + arrangementSizeDelta, newSizeConstraints + arrangementSizeDelta);
}

void Widget::OnPreferredSizeChanged(const Size &oldPreferredSize, const Size &newPreferredSize)
{
	if (mDebugSizePreferredBox)
		mDebugSizePreferredBox->SetSize(mSizeConstraints.Preferred);

	HandlePreferredSizeChanged(oldPreferredSize, newPreferredSize);
	mSizePreferredChanged(oldPreferredSize, newPreferredSize);
}

SizeSemiresolved Widget::GetSemiresolvedArrangementSize() const
{
	// TODO: Rename GetEffectiveStyle to GetComputedStyle
	if (GetEffectiveIsPresented())
		return GetEffectiveStyle().Layout.GetSemiresolvedArrangementSize(GetPreferredSize());
	else
		return SizeSemiresolved::Zero;
}

void Widget::OnArrangementSemiresolvedSizeChanged(const SizeSemiresolved &oldSize, const SizeSemiresolved &newSize)
{
	if (dynamic_cast<const Widget *>(GetParent()) == nullptr)
		UpdateSelfLayoutSize();

	mArrangementSizeSemiresolvedChanged(oldSize, newSize);
}

vec<Length, 3> Widget::GetMinimumResolvedArrangementSize() const
{
	const auto &layout = GetEffectiveStyle().Layout;
	const auto thicknessDelta = layout.GetArrangementBoxThickness().GetSizeDelta();
	const auto minimumArrangementSize = GetMinimumSize() + thicknessDelta;
	const auto semiresolved = GetSemiresolvedArrangementSize();

	return
		{
			semiresolved.X.Resolve(X(minimumArrangementSize)),
			semiresolved.Y.Resolve(Y(minimumArrangementSize)),
			semiresolved.Z.Resolve(Z(minimumArrangementSize))
		};
}

vec<Length, 3> Widget::GetPreferredResolvedArrangementSize() const
{
	const auto &layout = GetEffectiveStyle().Layout;
	const auto thicknessDelta = layout.GetArrangementBoxThickness().GetSizeDelta();
	const auto preferredArrangementSize = GetPreferredSize() + thicknessDelta;
	const auto semiresolved = GetSemiresolvedArrangementSize();

	return
		{
			semiresolved.X.Resolve(X(preferredArrangementSize)),
			semiresolved.Y.Resolve(Y(preferredArrangementSize)),
			semiresolved.Z.Resolve(Z(preferredArrangementSize))
		};
}

void Widget::SetGestureBoundingBox(const Box &gestureBoundingBox)
{
	if (!Box(Pose(), mSize).Contains(gestureBoundingBox))
		throw invalid_argument("Custom Gesture Bounding Box must not exceed Widget size box.");
	
	UiElement::SetGestureBoundingBox(gestureBoundingBox);
}

shared_ptr<Stylesheet> Widget::GetSpecifiedStylesheet() const
{
	return mStylesheetSpecified;
}

void Widget::SetSpecifiedStylesheet(shared_ptr<Stylesheet> stylesheet)
{
	const auto oldStylesheet = exchange(mStylesheetSpecified, move(stylesheet));
	
	InvalidateStylesheets();
	
	OnStylesheetChanged(oldStylesheet, mStylesheetSpecified);
}

void Widget::SetSpecifiedSize(const SizeSpec &size)
{
	const auto specifiedStyle = GetSpecifiedStyle();
	auto newBlock = specifiedStyle.GetBlock();
	newBlock.Layout.Size = size;

	SetSpecifiedStyle(StyleSpec(specifiedStyle.GetTags(), newBlock));
}

void Widget::UpdateSelfLayoutSize()
{
	const auto arrangementSizeSemiresolved = GetSemiresolvedArrangementSize();
	
	if (const auto parent = dynamic_cast<const Widget *>(GetParent()))
		SetArrangementSizeInternal(arrangementSizeSemiresolved.Resolve(parent->GetSize()));
	else
		SetArrangementSizeInternal(GetPreferredResolvedArrangementSize());
}

void Widget::OnStylesheetChanged(const shared_ptr<Stylesheet> &oldStylesheet, const shared_ptr<Stylesheet> &newStylesheet)
{
	// TODO: Invoke events.
}

Flow Widget::GetEffectiveFlow() const
{
	return GetEffectiveStyle().Flows.GetPreferredFlow();
}

bool Widget::GetIsBeingDragged() const
{
	return mBoxing.GetGrabbed();
}

void Widget::SetDebugSizeBoxIsVisible(bool isVisible)
{
	if (isVisible)
	{
		if (!mDebugSizeBox)
		{
			mDebugSizeBox = make_unique<WireCube>();
			// TODO: Styling debug-sizebox-material property
			mDebugSizeBox->SetMaterial(SolidColorMaterial(0.0, 1.0, 0.0));
			mDebugSizeBox->SetSize(mSize);

			AddChildUnowned(mDebugSizeBox);
		}
	}
	else
	{
		if (mDebugSizeBox)
		{
			RemoveChild(mDebugSizeBox);
			mDebugSizeBox = nullptr;
		}
	}
}

void Widget::SetDebugPreferredSizeBoxIsVisible(bool isVisible)
{
	if (isVisible)
	{
		if (!mDebugSizePreferredBox)
		{
			mDebugSizePreferredBox = make_unique<WireCube>();
			// TODO: Styling debug-preferredsizebox-material property
			mDebugSizePreferredBox->SetMaterial(SolidColorMaterial(0.0, 1.0, 1.0));
			mDebugSizePreferredBox->SetSize(mSizeConstraints.Preferred);

			AddChildUnowned(mDebugSizePreferredBox);
		}
	}
	else
	{
		if (mDebugSizePreferredBox)
		{
			RemoveChild(mDebugSizePreferredBox);
			mDebugSizePreferredBox = nullptr;
		}
	}
}
void Widget::SetDebugArrangementBoxIsVisible(bool isVisible)
{
	if (isVisible)
	{
		if (!mDebugArrangementBox)
		{
			mDebugArrangementBox = make_unique<WireCube>();
			// TODO: Styling debug-arrangementbox-material property
			mDebugArrangementBox->SetMaterial(SolidColorMaterial(1.0, 0.5, 0.0));

			const auto &arrangementThickness = GetEffectiveStyle().Layout.GetArrangementBoxThickness();
			mDebugArrangementBox->SetPose(-arrangementThickness.GetCenterDelta());
			mDebugArrangementBox->SetSize(GetArrangementSize());

			AddChildUnowned(mDebugArrangementBox);
		}
	}
	else
	{
		if (mDebugArrangementBox)
		{
			RemoveChild(mDebugArrangementBox);
			mDebugArrangementBox = nullptr;
		}
	}
}

void Widget::SetArrangementBox(Widget *widget, const Box &box)
{
	if (GetChildren().count(widget))
		widget->SetArrangementBoxInternal(box);
	else
		throw std::invalid_argument("Widget must be child.");
}

void Widget::SetArrangementBox(Widget *widget, const Pose &pose, const vec<Length, 3> &size)
{
	SetArrangementBox(widget, Box(pose, size));
}

void Widget::SetArrangementSize(Widget *widget, vec<Length, 3> size)
{
	SetArrangementBox(widget, widget->GetArrangementPose(), size);
}
