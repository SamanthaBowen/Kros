#include "Widget.hpp"

#include <limits>
#include <stdexcept>
#include <utility>

#include <boost/algorithm/clamp.hpp>

#include "Unicorn/Xr/Gestures/Pointing.hpp"
#include "Unicorn/Xr/Gestures/Touch.hpp"

#include "Unicorn/Xr/Reference/Metric.hpp"

using namespace std;

using boost::algorithm::clamp;
using namespace boost::qvm;
using namespace boost::signals2;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::detail;
using namespace Unicorn::Xr::detail::Parts;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Gestures;
using namespace Unicorn::Xr::Reference;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Containers;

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
	Entity(move(name)),
	mSize({0, 0, 0}),
	mSizeMinimum({ 0.0*m, 0.0*m, 0.0*m }),
	mSizePreferred({ 0.04*m, 0.04*m, 0.04*m }),
	mSizeMaximum({ inf*m, inf*m, inf*m }),
	mIsAutoSized(true),
	mPointingCount(0),
	mTouchCount(0),
	mGrabCount(0)
{
	Entity::SetGestureBoundingBox(Box(Pose(), mSize));

	mParentChangedConnection =
		AddParentChangedHandler
		(
			[this](auto &&o, auto &&n)
			{
				UpdateAutoSize();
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

	if (container && container->mWidgetInfos.count(this))
		return container;
	else
		return nullptr;
}

void Widget::SetPose(const Pose &pose)
{
	if (auto container = GetContainer())
	{
		const auto movable = container->GetWidgetProgrammerMovable(this);

		if (!movable)
			throw logic_error("Widget's Container does not allow moving of Widget.");
	}

	SetPoseInternal(pose);
}

void Widget::SetPoseInternal(const Pose &pose)
{
	Entity::SetPose(pose);
}

void Widget::SetAbsoluteOrientation(const quat<double> &orientation)
{
	if (auto parent = GetParent())
		SetOrientation(inverse(parent->GetAbsoluteOrientation()) * orientation);
	else
		SetOrientation(orientation);
}

void Widget::SetSize(const vec<Length, 3> &size)
{
	if (auto container = GetContainer())
	{
		auto resizable = container->GetWidgetProgrammerResizableDimensions(this);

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

void Widget::SetSize(optional<Length> width, optional<Length> height, optional<Length> depth)
{
	if (auto container = GetContainer())
	{
		auto resizable = container->GetWidgetProgrammerResizableDimensions(this);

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

void Widget::SetSizeInternal(const vec<Length, 3> &size)
{
	const auto oldSize = exchange(mSize, size);

	X(mSize) = clamp(X(mSize), X(mSizeMinimum), X(mSizeMaximum));
	Y(mSize) = clamp(Y(mSize), Y(mSizeMinimum), Y(mSizeMaximum));
	Z(mSize) = clamp(Z(mSize), Z(mSizeMinimum), Z(mSizeMaximum));

	Entity::SetGestureBoundingBox(Box(Pose(), mSize));

	if (mDebugSizeBox)
		mDebugSizeBox->SetSize(mSize);

	HandleSizeChanged(oldSize, mSize);
	mSizeChanged(oldSize, mSize);
}

namespace
{
	inline bool IsClamped(const vec<Length, 3> &size, const vec<Length, 3> &minSize, const vec<Length, 3> &maxSize)
	{
		return
			((X(minSize) <= X(size)) and (X(size) <= X(maxSize))) and
			((Y(minSize) <= Y(size)) and (Y(size) <= Y(maxSize))) and
			((Z(minSize) <= Z(size)) and (Z(size) <= Z(maxSize)));
	}
}

void Widget::SetSizeSpecs(const SizeSpecs &sizeSpecs)
{
	vec<Length, 3> oldSizeMinimum = exchange(mSizeMinimum, sizeSpecs.Minimum);
	vec<Length, 3> oldSizeMaximum = exchange(mSizeMaximum, sizeSpecs.Maximum);
	vec<Length, 3> oldSizePreferred = exchange(mSizePreferred, sizeSpecs.Preferred);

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

void Widget::SetMinimumSize(const vec<Length, 3> &minimumSize)
{
	const auto oldSizeMinimum = exchange(mSizeMinimum, minimumSize);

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

void Widget::SetMaximumSize(const vec<Length, 3> &maximumSize)
{
	const auto oldSizeMaximum = exchange(mSizeMaximum, maximumSize);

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

void Widget::SetPreferredSize(const vec<Length, 3> &preferredSize)
{
	const auto oldSizePreferred = exchange(mSizePreferred, preferredSize);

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

optional<Layout::Flow> Widget::GetSpecifiedLayoutFlow() const
{
	return mLayoutFlowSpecified;
}

void Widget::SetSpecifiedLayoutFlow(optional<Layout::Flow> layoutFlow)
{
	auto oldFlow = exchange(mLayoutFlowSpecified, layoutFlow);

	OnSpecifiedLayoutFlowChange(oldFlow, layoutFlow);
}

bool Widget::GetIsBeingTouched() const
{
	return mTouchCount > 0;
}

bool Widget::GetIsBeingGrabbed() const
{
	return mGrabCount > 0;
}

void Widget::SetGestureBoundingBox(const Box &gestureBoundingBox)
{
	if (!Box(Pose(), mSize).Contains(gestureBoundingBox))
		throw invalid_argument("Custom Gesture Bounding Box must not exceed Widget size box.");
	
	Entity::SetGestureBoundingBox(gestureBoundingBox);
}

void Widget::UpdateAutoSize()
{
	// Only directly set size if AutoSized and widget is not a container item.
	if (mIsAutoSized && !GetContainer())
		SetSizeInternal(mSizePreferred);
}

void Widget::OnTargetedByGesture(shared_ptr<Gesture> gesture)
{
	if (!mTargetingGestures.count(gesture))
	{
		mTargetingGestures.insert(gesture);
		mTargetedByGesture(gesture);

		if (dynamic_pointer_cast<const Pointing>(gesture))
		{
			if (++mPointingCount == 1)
				HandlePointingStarted();
		}
		else if (const auto &touch = dynamic_pointer_cast<Touch>(gesture))
		{
			if (++mTouchCount == 1)
				HandleIsBeingTouchedChanged(false, true);

			HandleTouchStarted(touch);
		}
		else if (const auto &grab = dynamic_pointer_cast<Grab>(gesture))
		{
			if (++mGrabCount == 1)
				HandleIsBeingGrabbedChanged(false, true);
			
			HandleGrabStarted(grab);
		}
		else if (const auto &push = dynamic_pointer_cast<Push>(gesture))
			HandlePushStarted(push);
	}
}

void Widget::OnUntargetedByGesture(shared_ptr<Gesture> gesture)
{
	if (mTargetingGestures.count(gesture))
	{
		mTargetingGestures.erase(gesture);
		mUntargetedByGesture(gesture);

		if (dynamic_pointer_cast<const Pointing>(gesture))
		{
			if (--mPointingCount == 0)
				HandlePointingEnded();
		}
		else if (const auto &touch = dynamic_pointer_cast<Touch>(gesture))
		{
			if (--mTouchCount == 0)
				HandleIsBeingTouchedChanged(true, false);

			HandleTouchEnded(touch);
		}
		else if (const auto &grab = dynamic_pointer_cast<Grab>(gesture))
		{
			if (--mGrabCount == 0)
				HandleIsBeingGrabbedChanged(true, false);
			
			HandleGrabEnded(grab);
		}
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

void Widget::SetIsDebugSizeBoxVisible(bool debugSizeBoxVisible)
{
	if (debugSizeBoxVisible)
	{
		if (!mDebugSizeBox)
		{
			mDebugSizeBox = make_unique<WireCube>(Material::Green);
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
