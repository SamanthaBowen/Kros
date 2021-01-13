#include "Widget.hpp"

#include <limits>
#include <stdexcept>
#include <utility>

#include <boost/algorithm/clamp.hpp>
#include <boost/dynamic_bitset.hpp>

#include "Unicorn/Xr/Gestures/Pointing.hpp"
#include "Unicorn/Xr/Gestures/Touch.hpp"

#include "Unicorn/Xr/Reference/Metric.hpp"

using namespace std;

using boost::dynamic_bitset;
using boost::algorithm::clamp;
using namespace boost::qvm;
using namespace boost::signals2;

using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::detail::Parts;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Gestures;
using namespace Unicorn::Xr::Reference;
using namespace Unicorn::Xr::Styling;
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
	StylableEntity(move(name)),
	mSize({0, 0, 0}),
	mSizeConstraints
	(
		{ 0*cm, 0*cm, 0*cm },
		{ 4*cm, 4*cm, 4*cm },
		{ inf*m, inf*m, inf*m }
	),
	mIsAutoSized(true),
	mStyleEffectiveFlow(Flow::LtrTtb),
	mPointingCount(0),
	mTouchCount(0),
	mGrabCount(0)
{
	mStyleEffectiveFlow = GetEffectiveStyle().Flows.GetPreferredFlow();
	
	Entity::SetGestureBoundingBox(Box(Pose(), mSize));

	mParentChangedConnection =
		AddParentChangedHandler
		(
			[this](auto &&o, auto &&n)
			{
				UpdateAutoSize();
			}
		);
	
	mStyleEffectiveChangedConnection =
		AddEffectiveStyleChangedHandler
		(
			[this](const auto &o, const auto &n)
			{
				mStyleEffectiveFlow = n.Flows.GetPreferredFlow();
				
				// TODO: Update Debug Size Box with debug-sizebox-material property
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

void Widget::SetSizeInternal(const vec<Length, 3> &size)
{
	const auto &sizeMinimum = mSizeConstraints.Minimum;
	const auto &sizeMaximum = mSizeConstraints.Maximum;
	
	const auto oldSize = exchange(mSize, Clamp(size, sizeMinimum, sizeMaximum));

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

void Widget::SetSizeConstraints(const SizeConstraints &sizeConstraints)
{
	SizeConstraints newSizeConstraints = sizeConstraints;

	newSizeConstraints.Preferred = Clamp(newSizeConstraints.Preferred, newSizeConstraints.Minimum, newSizeConstraints.Maximum);

	SizeConstraints oldSizeConstraints = exchange(mSizeConstraints, newSizeConstraints);

	if (mDebugSizeMinimumBox)
		mDebugSizeMinimumBox->SetSize(GetMinimumSize());

	// Update size.
	if (mIsAutoSized && !GetContainer())
		SetSizeInternal(GetPreferredSize());
	else if (!IsClamped(mSize, GetMinimumSize(), GetMaximumSize()))
		SetSizeInternal(GetSize());

	HandlePreferredSizeChanged(oldSizeConstraints.Preferred, GetPreferredSize());

	mSizeMinimumChanged(oldSizeConstraints.Minimum, GetMinimumSize());
	mSizeMaximumChanged(oldSizeConstraints.Maximum, GetMaximumSize());
	mSizePreferredChanged(oldSizeConstraints.Preferred, GetPreferredSize());

	mSizeConstraintsChanged
	(
		oldSizeConstraints,
		mSizeConstraints
	);
}

void Widget::SetMinimumSize(const vec<Length, 3> &minimumSize)
{
	const auto oldSizeMinimum = exchange(mSizeConstraints.Minimum, minimumSize);

	if (mDebugSizeMinimumBox)
		mDebugSizeMinimumBox->SetSize(GetMinimumSize());

	// Update size.
	if (!IsClamped(mSize, GetMinimumSize(), GetMaximumSize()))
		SetSizeInternal(GetSize());

	mSizeMinimumChanged(oldSizeMinimum, GetMinimumSize());

	mSizeConstraintsChanged
	(
		SizeConstraints(oldSizeMinimum, GetPreferredSize(), GetMaximumSize()),
		mSizeConstraints
	);
}

void Widget::SetMaximumSize(const vec<Length, 3> &maximumSize)
{
	const auto oldSizeMaximum = exchange(mSizeConstraints.Maximum, maximumSize);

	// Update size.
	if (!IsClamped(mSize, GetMinimumSize(), GetMaximumSize()))
		SetSizeInternal(GetSize());

	mSizeMaximumChanged(oldSizeMaximum, GetMaximumSize());

	mSizeConstraintsChanged
	(
		SizeConstraints(GetMinimumSize(), GetPreferredSize(), oldSizeMaximum),
		mSizeConstraints
	);
}

void Widget::SetPreferredSize(const vec<Length, 3> &preferredSize)
{
	const auto oldSizePreferred = exchange(mSizeConstraints.Preferred, preferredSize);

	//if (mDebugSizePreferredBox)
	//	mDebugSizePreferredBox->SetSize(GetPreferredSize());

	UpdateAutoSize();

	HandlePreferredSizeChanged(oldSizePreferred, GetPreferredSize());
	mSizePreferredChanged(oldSizePreferred, GetPreferredSize());

	mSizeConstraintsChanged
	(
		SizeConstraints(GetMinimumSize(), oldSizePreferred, GetMaximumSize()),
		mSizeConstraints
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

bool Widget::GetIsBeingPointedAt() const
{
	return mPointingCount > 0;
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

shared_ptr<Stylesheet> Widget::GetSpecifiedStylesheet() const
{
	return mStylesheetSpecified;
}

void Widget::SetSpecifiedStylesheet(shared_ptr<Stylesheet> stylesheet)
{
	const auto oldStylesheet = exchange(mStylesheetSpecified, move(stylesheet));
	
	UpdateEffectiveStyle();
	
	OnStylesheetChanged(oldStylesheet, mStylesheetSpecified);
}

void Widget::OnStylesheetChanged(const shared_ptr<Stylesheet> &oldStylesheet, const shared_ptr<Stylesheet> &newStylesheet)
{
	// TODO: Invoke events.
}

bool Widget::GetHasStylePseudoTag(Styling::StylePseudoTag tag) const
{
	return find(mStylePseudoTagsActive.begin(), mStylePseudoTagsActive.end(), tag) != mStylePseudoTagsActive.end();
}

void Widget::SetHasStylePseudoTag(Styling::StylePseudoTag tag, bool hasTag)
{
	const auto end = mStylePseudoTagsActive.end();
	const auto iter = find(mStylePseudoTagsActive.begin(), end, tag);
	const bool oldHasTag = (iter != end);

	if (hasTag)
	{
		if (!oldHasTag)
			mStylePseudoTagsActive.push_back(tag);
	}
	else
	{
		if (oldHasTag)
			mStylePseudoTagsActive.erase(iter);
	}

	if (oldHasTag != hasTag)
	{
		UpdateEffectiveStyle();
		mStylePseudoTagHasTagChanged(tag, hasTag);
	}
}

void Widget::SetHasStylePseudoTags(array_view<const StylePseudoTag> tags, unsigned long flags)
{
	dynamic_bitset<unsigned long> flagsChangedBitset(tags.size(), 0);
	dynamic_bitset<unsigned long> flagsBitset(tags.size(), flags);

	for (size_t i = 0; i < tags.size(); ++i)
	{
		const auto end = mStylePseudoTagsActive.end();
		const auto &tag = tags[i];
		const auto iter = find(mStylePseudoTagsActive.begin(), end, tag);
		const bool oldHasTag = (iter != end);

		if (flagsBitset.test(i))
		{
			// If the flag is not already active.
			if (!oldHasTag)
			{
				flagsChangedBitset.set(i, true);
				mStylePseudoTagsActive.push_back(tag);
			}
		}
		else
		{
			// If the flag is not already inactive.
			if (oldHasTag)
			{
				flagsChangedBitset.set(i, true);
				mStylePseudoTagsActive.erase(iter);
			}
		}
	}

	if (flagsChangedBitset.any())
	{
		UpdateEffectiveStyle();

		// Trigger tag changed event.
		for (size_t i = 0; i < tags.size(); ++i)
		{
			if (flagsChangedBitset.test(i))
				mStylePseudoTagHasTagChanged(tags[i], flagsBitset.test(i));
		}
	}
}

void Widget::GrabStylePseudoTagSwitch(StylePseudoTag tag)
{
	if (find(mStylePseudoTagsReserved.begin(), mStylePseudoTagsReserved.end(), tag) != mStylePseudoTagsReserved.end())
		throw logic_error("Only one Switch per Entity-StylePseudoTag pair allowed.");
	
	mStylePseudoTagsReserved.push_back(tag);
}

void Widget::ReleaseStylePseudoTagSwitch(StylePseudoTag tag)
{
	mStylePseudoTagsReserved.erase(find(mStylePseudoTagsReserved.begin(), mStylePseudoTagsReserved.end(), tag));
}

const Flow &Widget::GetEffectiveFlow() const
{
	return mStyleEffectiveFlow;
}

void Widget::UpdateAutoSize()
{
	// Only directly set size if AutoSized and widget is not a container item.
	if (mIsAutoSized && !GetContainer())
		SetSizeInternal(GetPreferredSize());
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

void Widget::SetDebugMinimumSizeBoxIsVisible(bool isVisible)
{
	if (isVisible)
	{
		if (!mDebugSizeMinimumBox)
		{
			mDebugSizeMinimumBox = make_unique<WireCube>();
			// TODO: Styling debug-sizebox-material property
			mDebugSizeMinimumBox->SetMaterial(SolidColorMaterial(0.0, 1.0, 1.0));
			mDebugSizeMinimumBox->SetSize(mSize);

			AddChildUnowned(mDebugSizeMinimumBox);
		}
	}
	else
	{
		if (mDebugSizeMinimumBox)
		{
			RemoveChild(mDebugSizeMinimumBox);
			mDebugSizeMinimumBox = nullptr;
		}
	}
}
