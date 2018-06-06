#include "Widget.hpp"

#include <limits>
#include <stdexcept>
#include <utility>

#include <boost/algorithm/clamp.hpp>

#include "Unicorn/Xr/Gestures/Pointing.hpp"
#include "Unicorn/Xr/Gestures/Touch.hpp"

using namespace std;

using boost::algorithm::clamp;
using namespace boost::qvm;
using namespace boost::signals2;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr::Flow;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Gestures;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Containers;

Widget::Widget() :
	Widget("Unnamed Widget")
{
}

Widget::Widget(const utf8 &name) :
	Entity(name),
	mSize({0, 0, 0}),
	mSizeMinimum({0.0, 0.0, 0.0}),
	mSizePreferred({0.04, 0.04, 0.04}),
	mSizeMaximum({numeric_limits<double>::infinity(), numeric_limits<double>::infinity(), numeric_limits<double>::infinity()}),
	mIsAutoSized(true),
	mPointingCount(0),
	mTouchCount(0)
{
	SetGestureBoundingBox(Box(Pose(), mSize));

	mParentChangedConnection =
		AddParentChangedHandler
		(
			[this](auto &&o, auto &&n)
			{
				UpdateAutoSize();
			}
		);
}

shared_ptr<Container> Widget::GetContainer()
{
	const auto container = dynamic_pointer_cast<Container>(GetParent());

	if (container && container->mWidgetInfos.count(static_pointer_cast<Widget>(shared_from_this())))
		return container;
	else
		return nullptr;
}

void Widget::SetPose(const Pose &pose)
{
	if (auto container = GetContainer())
	{
		auto movable = container->GetWidgetProgrammerMovable(static_pointer_cast<Widget>(shared_from_this()));

		if (!movable)
			throw logic_error("Widget's Container does not allow moving of Widget.");
	}

	SetPoseInternal(pose);
}

void Widget::SetAbsoluteOrientation(const quat<double> &orientation)
{
	if (auto parent = GetParent())
		SetOrientation(inverse(parent->GetAbsoluteOrientation()) * orientation);
	else
		SetOrientation(orientation);
}

void Widget::SetSize(const vec<double, 3> &size)
{
	if (auto container = GetContainer())
	{
		auto resizable = container->GetWidgetProgrammerResizableDimensions(static_pointer_cast<Widget>(shared_from_this()));

		if (!X(resizable) || !Y(resizable) || !Z(resizable))
			throw logic_error("Widget's Container does not allow resizing of Widget along certain dimensions.");
	}
	else
	{
		if (mIsAutoSized)
			SetIsAutoSized(false);
	}

	SetSizeInternal(size);
}

void Widget::SetSize(optional<double> width, optional<double> height, optional<double> depth)
{
	if (auto container = GetContainer())
	{
		auto resizable = container->GetWidgetProgrammerResizableDimensions(static_pointer_cast<Widget>(shared_from_this()));

		if
		(
			(width && !X(resizable)) ||
			(height && !Y(resizable)) ||
			(depth && !Z(resizable))
		)
			throw logic_error("Widget's Container does not allow resizing of Widget along certain dimensions.");
	}

	if (mIsAutoSized)
		SetIsAutoSized(false);

	SetSizeInternal
	(
		{
			width ? *width : X(mSize),
			height ? *height : Y(mSize),
			depth ? *depth : Z(mSize)
		}
	);
}

void Widget::SetPoseInternal(const Pose &pose)
{
	Entity::SetPose(pose);
}

void Widget::SetSizeInternal(const vec<double, 3> &size)
{
	vec<double, 3> oldSize = exchange(mSize, size);

	X(mSize) = clamp(X(mSize), X(mSizeMinimum), X(mSizeMaximum));
	Y(mSize) = clamp(Y(mSize), Y(mSizeMinimum), Y(mSizeMaximum));
	Z(mSize) = clamp(Z(mSize), Z(mSizeMinimum), Z(mSizeMaximum));

	SetGestureBoundingBox(Box(Pose(), mSize));

	if (mDebugSizeBox)
		mDebugSizeBox->SetScale(mSize);

	HandleSizeChanged(oldSize, mSize);
	mSizeChanged(oldSize, mSize);
}

namespace
{
	inline bool IsClamped(const vec<double, 3> &size, const vec<double, 3> &minSize, const vec<double, 3> &maxSize)
	{
		return
			((X(minSize) <= X(size)) and (X(size) <= X(maxSize))) and
			((Y(minSize) <= Y(size)) and (Y(size) <= Y(maxSize))) and
			((Z(minSize) <= Z(size)) and (Z(size) <= Z(maxSize)));
	}
}

void Widget::SetSizeSpecs(const SizeSpecs &sizeSpecs)
{
	vec<double, 3> oldSizeMinimum = exchange(mSizeMinimum, sizeSpecs.Minimum);
	vec<double, 3> oldSizeMaximum = exchange(mSizeMaximum, sizeSpecs.Maximum);
	vec<double, 3> oldSizePreferred = exchange(mSizePreferred, sizeSpecs.Preferred);

	//if (mDebugSizeBox)
	//	mDebugSizeBox->SetScale(mSizePreferred);

	// Update size.
	if (mIsAutoSized && !GetContainer())
		SetSizeInternal(mSizePreferred);
	else if (!IsClamped(mSize, mSizeMinimum, mSizeMaximum))
		SetSizeInternal(GetSize());

	HandlePreferredSizeChanged(oldSizePreferred, mSizePreferred);

	mSizeMinimumChanged(oldSizeMinimum, mSizeMinimum);
	mSizeMaximumChanged(oldSizeMaximum, mSizeMaximum);
	mSizePreferredChanged(oldSizePreferred, mSizePreferred);

	mSizeSpecsChanged
	(
		SizeSpecs(oldSizeMinimum, oldSizePreferred, oldSizeMaximum),
		GetSizeSpecs()
	);
}

void Widget::SetMinimumSize(const vec<double, 3> &minimumSize)
{
	vec<double, 3> oldSizeMinimum = exchange(mSizeMinimum, minimumSize);

	// Update size.
	if (!IsClamped(mSize, mSizeMinimum, mSizeMaximum))
		SetSizeInternal(GetSize());

	mSizeMinimumChanged(oldSizeMinimum, mSizeMinimum);

	mSizeSpecsChanged
	(
		SizeSpecs(oldSizeMinimum, mSizePreferred, mSizeMaximum),
		GetSizeSpecs()
	);
}

void Widget::SetMaximumSize(const vec<double, 3> &maximumSize)
{
	vec<double, 3> oldSizeMaximum = exchange(mSizeMaximum, maximumSize);

	// Update size.
	if (!IsClamped(mSize, mSizeMinimum, mSizeMaximum))
		SetSizeInternal(GetSize());

	mSizeMaximumChanged(oldSizeMaximum, mSizeMaximum);

	mSizeSpecsChanged
	(
		SizeSpecs(mSizeMinimum, mSizePreferred, oldSizeMaximum),
		GetSizeSpecs()
	);
}

void Widget::SetPreferredSize(const vec<double, 3> &preferredSize)
{
	vec<double, 3> oldSizePreferred = exchange(mSizePreferred, preferredSize);

	//if (mDebugSizeBox)
	//	mDebugSizeBox->SetScale(mSizePreferred);

	UpdateAutoSize();

	HandlePreferredSizeChanged(oldSizePreferred, mSizePreferred);
	mSizePreferredChanged(oldSizePreferred, mSizePreferred);

	mSizeSpecsChanged
	(
		SizeSpecs(mSizeMinimum, oldSizePreferred, mSizeMaximum),
		GetSizeSpecs()
	);
}

void Widget::SetIsAutoSized(bool isAutoSized)
{
	auto oldIsAutoSized = exchange(mIsAutoSized, isAutoSized);

	if (oldIsAutoSized != isAutoSized)
	{
		UpdateAutoSize();

		mIsAutoSizedChanged(oldIsAutoSized, isAutoSized);
	}
}

optional<ContentFlow> Widget::GetSpecifiedFlow() const
{
	return mFlowSpecified;
}

void Widget::SetFlow(optional<ContentFlow> flow)
{
	auto oldFlow = exchange(mFlowSpecified, flow);

	OnSpecifiedFlowChange(oldFlow, flow);
}

Widget::GestureSubscription::GestureSubscription(connection &&unmadeConnection) :
	UnmadeConnection(unmadeConnection)
{
}

bool Widget::GetIsBeingTouched() const
{
	return mTouchCount > 0;
}

void Widget::UpdateAutoSize()
{
	// Only directly set size if AutoSized and widget is not a container item.
	if (mIsAutoSized && !GetContainer())
		SetSizeInternal(mSizePreferred);
}

void Widget::OnTargetedByGesture(shared_ptr<Gesture> gesture)
{
	if (!mGestureSubscriptions.count(gesture))
	{
		mGestureSubscriptions.emplace
		(
			piecewise_construct,
			make_tuple(gesture),
			make_tuple(gesture->AddUnmadeHandler([this, gesture] (){ OnUntargetedByGesture(gesture); }))
		);
		mTargetedByGesture(gesture);

		if (dynamic_pointer_cast<const Pointing>(gesture))
		{
			if (++mPointingCount == 1)
				HandlePointingStarted();
		}
		else if (const auto &touch = dynamic_pointer_cast<Touch>(gesture))
		{
			++mTouchCount;
			HandleTouchStarted(touch);
		}
		else if (const auto &grab = dynamic_pointer_cast<Grab>(gesture))
			HandleGrabStarted(grab);
		else if (const auto &push = dynamic_pointer_cast<Push>(gesture))
			HandlePushStarted(push);
	}
}

void Widget::OnUntargetedByGesture(shared_ptr<Gesture> gesture)
{
	if (mGestureSubscriptions.count(gesture))
	{
		mGestureSubscriptions.erase(gesture);
		mUntargetedByGesture(gesture);

		if (dynamic_pointer_cast<const Pointing>(gesture))
		{
			if (--mPointingCount == 0)
				HandlePointingEnded();
		}
		else if (const auto &touch = dynamic_pointer_cast<Touch>(gesture))
		{
			--mTouchCount;

			HandleTouchEnded(touch);
		}
		else if (const auto &grab = dynamic_pointer_cast<Grab>(gesture))
			HandleGrabEnded(grab);
		else if (const auto &push = dynamic_pointer_cast<Push>(gesture))
			HandlePushEnded(push);
	}
}

void Widget::HandlePointingStarted()
{
}

void Widget::HandlePointingEnded()
{
}

void Widget::HandleTouchStarted(const shared_ptr<Touch> &touch)
{
}

void Widget::HandleTouchEnded(const shared_ptr<Touch> &touch)
{
}

void Widget::HandleGrabStarted(const shared_ptr<Grab> &grab)
{
}

void Widget::HandleGrabEnded(const shared_ptr<Grab> &grab)
{
}

void Widget::HandlePushStarted(const shared_ptr<Push> &push)
{
}

void Widget::HandlePushEnded(const shared_ptr<Push> &push)
{
}

void Widget::SetDebugSizeBoxVisible(bool debugSizeBoxVisible)
{
	if (debugSizeBoxVisible)
	{
		if (!mDebugSizeBox)
		{
			mDebugSizeBox = yield_shared(new detail::Basics::Proxy());
			mDebugSizeBox->SetMesh(GetTheme()->GetWireCubeMesh());
			mDebugSizeBox->SetMaterial(GetTheme()->GetGreenMaterial());
			mDebugSizeBox->SetScale(mSize);

			AddChild(mDebugSizeBox);

			mDebugSizeBoxThemeChangedConnection =
				AddThemeChangedHandler
				(
					[this]()
					{
						mDebugSizeBox->SetMesh(GetTheme()->GetWireCubeMesh());
						mDebugSizeBox->SetMaterial(GetTheme()->GetGreenMaterial());
					}
				);
		}
	}
	else
	{
		if (mDebugSizeBox)
		{
			mDebugSizeBoxThemeChangedConnection.disconnect();
			RemoveChild(mDebugSizeBox);
			mDebugSizeBox = nullptr;
		}
	}
}
