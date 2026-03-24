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

#include "UiElement.hpp"

#include <boost/dynamic_bitset.hpp>

#include "detail/Parts/WireCube.hpp"
#include "Gestures/Pointing.hpp"
#include "Scenes/Materials/SolidColorMaterial.hpp"

using namespace std;
using boost::dynamic_bitset;
using namespace Kros::Utils;
using namespace Kros::Utils::Text;
using namespace Kros::Aux::Graphics::Colors;

using namespace Kros::XrUi;
using namespace Kros::XrUi::detail::Parts;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Gestures;
using namespace Kros::XrUi::Scenes;
using namespace Kros::XrUi::Styling;

namespace
{
	constexpr auto infLength = Length::from_value(numeric_limits<double>::infinity());
}

UiElement::UiElement() :
	UiElement("Unnamed UI Element")
{
}

UiElement::UiElement(const utf8 &name) :
	UiElement(utf8(name))
{
}

UiElement::UiElement(utf8 &&name) :
	StylableEntity(move(name)),
	mBoundingBoxGesture
	(
		Pose(),
		infLength, infLength, infLength
	),
	mPointingCount(0),
	mTouchCount(0),
	mGrabCount(0),
	mStyleGrabbedSwitch(CreateStylePseudoTagSwitch(StylePseudoTag::Grabbed))
{
}

UiElement::~UiElement()
{
}

Box UiElement::GetGestureBoundingBox() const
{
	return mBoundingBoxGesture;
}

void UiElement::SetGestureBoundingBox(const Box &box)
{
	Box oldBox = exchange(mBoundingBoxGesture, box);

	if (mDebugGestureBox)
	{
		mDebugGestureBox->SetPose(mBoundingBoxGesture.Pose);
		mDebugGestureBox->SetSize(mBoundingBoxGesture.Size);
	}

	//mBoundingBoxGestureChanged(oldBox, mBoundingBoxGesture);
}

void UiElement::SetIsDebugGestureBoxVisible(bool isDebugGestureBoxVisible)
{
	if (isDebugGestureBoxVisible)
	{
		if (!mDebugGestureBox)
		{
			mDebugGestureBox = make_unique<WireCube>();
			mDebugGestureBox->SetPose(mBoundingBoxGesture.Pose);
			mDebugGestureBox->SetSize(mBoundingBoxGesture.Size);
			
			// TODO: Style debug-gesturebox-material?
			mDebugGestureBox->SetMaterial(SolidColorMaterial(Color(1.0, 0.0, 0.0)));

			AddChildUnowned(mDebugGestureBox);
		}
	}
	else
	{
		if (mDebugGestureBox)
		{
			RemoveChild(mDebugGestureBox);
			mDebugGestureBox = nullptr;
		}
	}
}

bool UiElement::GetIsBeingPointedAt() const
{
	return mPointingCount > 0;
}

bool UiElement::GetIsBeingTouched() const
{
	return mTouchCount > 0;
}

bool UiElement::GetIsBeingGrabbed() const
{
	return mGrabCount > 0;
}

void UiElement::OnTargetedByGesture(shared_ptr<Gesture> gesture)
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
				OnIsBeingGrabbedChanged(false, true);
			
			HandleGrabStarted(grab);
		}
		else if (const auto &push = dynamic_pointer_cast<Push>(gesture))
			HandlePushStarted(push);
	}
}

void UiElement::OnUntargetedByGesture(shared_ptr<Gesture> gesture)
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
				OnIsBeingGrabbedChanged(true, false);
			
			HandleGrabEnded(grab);
		}
		else if (const auto &push = dynamic_pointer_cast<Push>(gesture))
			HandlePushEnded(push);
	}
}

void UiElement::OnIsBeingGrabbedChanged(bool oldIsGrabbed, bool newIsGrabbed)
{
	HandleIsBeingGrabbedChanged(oldIsGrabbed, newIsGrabbed);
	mStyleGrabbedSwitch.Set(newIsGrabbed);
}

pair<const StylePseudoTag *, const StylePseudoTag *> UiElement::GetStylePseudoTags() const
{
	return { mStylePseudoTagsActive.data(), mStylePseudoTagsActive.data() + mStylePseudoTagsActive.size() };
}

bool UiElement::GetHasStylePseudoTag(Styling::StylePseudoTag tag) const
{
	return find(mStylePseudoTagsActive.begin(), mStylePseudoTagsActive.end(), tag) != mStylePseudoTagsActive.end();
}

void UiElement::SetHasStylePseudoTag(Styling::StylePseudoTag tag, bool hasTag)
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
		InvalidateStyleKey();
}

void UiElement::SetHasStylePseudoTags(array_view<const StylePseudoTag> tags, unsigned long flags)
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
		InvalidateStyleKey();
}

void UiElement::GrabStylePseudoTagSwitch(StylePseudoTag tag)
{
	if (find(mStylePseudoTagsReserved.begin(), mStylePseudoTagsReserved.end(), tag) != mStylePseudoTagsReserved.end())
		throw logic_error("Only one Switch per Entity-StylePseudoTag pair allowed.");
	
	mStylePseudoTagsReserved.push_back(tag);
}

void UiElement::ReleaseStylePseudoTagSwitch(StylePseudoTag tag)
{
	mStylePseudoTagsReserved.erase(find(mStylePseudoTagsReserved.begin(), mStylePseudoTagsReserved.end(), tag));
}
