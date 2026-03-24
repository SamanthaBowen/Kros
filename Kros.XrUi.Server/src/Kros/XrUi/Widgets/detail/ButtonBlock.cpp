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

#include <cmath>
#include <limits>

#include <boost/algorithm/clamp.hpp>
#include <boost/qvm/quat_operations.hpp>

#include "Kros/XrUi/Gestures/Grab.hpp"
#include "Kros/XrUi/Gestures/Push.hpp"
#include "Kros/XrUi/Gestures/RelativeGrab.hpp"
#include "Kros/XrUi/Gestures/RelativePush.hpp"

#include "ButtonBlock.hpp"

using namespace std;

using namespace boost::algorithm;
using namespace boost::qvm;
using namespace boost::signals2;

using namespace Kros::Utils;

using namespace Kros::XrUi;
using namespace Kros::XrUi::detail;
using namespace Kros::XrUi::detail::Parts;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Gestures;
using namespace Kros::XrUi::Widgets;
using namespace Kros::XrUi::Widgets::detail;

namespace
{
	constexpr auto zeroLength = Length::from_value(0);
}

ButtonBlock::GrabInfo::GrabInfo(const shared_ptr<RelativeGrab> &relative, connection &&moveConnection) :
	Relative(relative),
	Travel(zeroLength),
	MoveConnection(move(moveConnection))
{
}

ButtonBlock::PushInfo::PushInfo(connection &&boxChangedConnection, connection &&unmadeConnection) :
	BoxChangedConnection(move(boxChangedConnection)),
	UnmadeConnection(move(unmadeConnection))
{
}

ButtonBlock::ButtonBlock() :
	SimpleUiElement("Button Block"),
	mMinZ(),
	mMaxZ(),
	mCube(AddChildUnowned(make_unique<Cube>())),
	mIsHighlighted(false)
{
}

bool ButtonBlock::GetGrabTargetableImpl() const
{
	return true;
}

bool ButtonBlock::GetPushTargetableImpl() const
{
	return true;
}

Length ButtonBlock::GetMinZ() const
{
	return mMinZ;
}

void ButtonBlock::SetMinZ(Length minZ)
{
	mMinZ = minZ;
}

Length ButtonBlock::GetMaxZ() const
{
	return mMaxZ;
}

void ButtonBlock::SetMaxZ(Length maxZ)
{
	mMaxZ = maxZ;

	if (mGrabs.size() == 0 && mPushes.size() == 0)
		SetPosition(0, 0, mMaxZ);
}

void ButtonBlock::CancelAllGestures()
{
	mGrabs.clear();
	mPushes.clear();
}

void ButtonBlock::HandleEffectiveStyleChanged(const Styling::Style &oldStyle, const Styling::Style &newStyle)
{
	mCube->SetMaterial(newStyle.Model.Material);
}

void ButtonBlock::HandleSizeChanged(const Size &oldSize, const Size &newSize)
{
	mCube->SetSize(newSize);
}

void ButtonBlock::HandleGrabStarted(const shared_ptr<Grab> &grab)
{
	shared_ptr<RelativeGrab> relative = make_shared<RelativeGrab>(grab, GetParent()->GetSpace());

	mGrabs.emplace
	(
		piecewise_construct,
		make_tuple(grab),
		make_tuple
		(
			relative,
			relative->AddPoseChangedHandler
			(
				[this, relative](auto &&o, auto &&n)
				{
					HandleGrabMoved(relative, o, n);
				}
			)
		)
	);
}

void ButtonBlock::HandleGrabEnded(const shared_ptr<Grab> &grab)
{
	mGrabs.erase(grab);

	if (!mGrabs.size())
	{
		const auto &positionOld = GetPosition();

		SetPosition(X(positionOld), Y(positionOld), mMaxZ);
	}
}

void ButtonBlock::HandlePushStarted(const shared_ptr<Push> &push)
{
	if (!mPushes.count(push))
	{
		if (const auto pushInfo = push->GetInfoRelativeTo(GetSpace()))
		{
			auto pv = pushInfo->GetBox().Penetrates(GetGestureBoundingBox());

			// Check if the push direction is forward and we are pushing on the front.
			if (pv and (Z(pushInfo->GetDirection()) < 0.0) and (Z(*pv) < zeroLength))
			{
				mPushes.emplace
				(
					piecewise_construct,
					make_tuple(push),
					make_tuple
					(
						push->AddBoxChangedHandler
						(
							GetParent()->GetSpace(),
							[this, push](auto &&o, auto &&n)
							{
								HandlePushBoxChanged(push, o, n);
							}
						),
						push->AddUnmadeHandler
						(
							[this, push]()
							{
								mPushes.erase(push);
								const auto &positionOld = GetPosition();
								SetPosition(X(positionOld), Y(positionOld), mMaxZ);
							}
						)
					)
				);
			}
		}
	}
}

void ButtonBlock::HandlePushEnded(const shared_ptr<Push> &push)
{
}

void ButtonBlock::HandleGrabMoved
(
	const shared_ptr<Gestures::RelativeGrab> &grab,
	const optional<Pose> &grabPoseOld, const optional<Pose> &grabPoseNew
)
{
	bool activeGrab = true;

	// HACK: If there is no spatial relation, use default pose.
	const auto grabZNew = Z(grabPoseNew.value_or(Pose()).Position);
	
	// HACK: If there was previously no spatial relation, use default pose.
	auto zOld = Z(grabPoseOld.value_or(Pose()).Position);
	auto zNew = grabZNew;

	for (auto &&grabCannidatePair : mGrabs)
	{
		auto &cannidate = grabCannidatePair.second.Relative;

		if (cannidate != grab)
		{
			// HACK: If there is no spatial relation, use default pose.
			const auto cannidateZ = Z(cannidate->GetPose().value_or(Pose()).Position);

			// Prioritize grabs farthest away from triggering button.

			if (zOld < cannidateZ)
				zOld = cannidateZ;

			if (zNew < cannidateZ)
			{
				zNew = cannidateZ;
				activeGrab = false;
			}
		}
	}

	const auto travel = mGrabs.at(grab->GetAbsolute()).Travel + zNew - zOld;

	if (!activeGrab and (grabZNew < mMinZ or mMaxZ < grabZNew))
		mGrabs.erase(grab->GetAbsolute());
	else
		mGrabs.at(grab->GetAbsolute()).Travel = travel;

	const auto &positionOld = GetPosition();

	SetPosition(X(positionOld), Y(positionOld), clamp(mMaxZ + travel, mMinZ, mMaxZ));
}

void ButtonBlock::HandlePushBoxChanged
(
	const shared_ptr<Push> &push,
	const optional<Box> &pushBoxOld, const optional<Box> &pushBoxNew
)
{
	// Prioritize grabs and drop all pushes.
	if (mGrabs.size())
		mPushes.clear();
	else
	{
		const auto &poseOld = GetPose();
		bool release = false;

		if (pushBoxNew)
		{
			const auto &pushBoxNewR = pushBoxNew->RelativeTo(poseOld);
			const auto &gestureBoundingBox = GetGestureBoundingBox();

			//const auto pv = pushBoxNewR.GetContactOffsetFrom(gestureBoundingBox, vec<double, 3>{ 0, 0, -1 });
			//const auto pvz = Z(pv);

			Length pvz = Length::from_value(numeric_limits<double>::infinity());

			for (const auto corner : pushBoxNewR.GetCorners())
			{
				const auto delta = Z(corner) - Z(gestureBoundingBox.Size)/2;

				if (delta < pvz)
					pvz = delta;
			}

			// Make sure there's still XY containment.
			if
			(
				!pushBoxNewR.Penetrates
				(
					Box
					(
						gestureBoundingBox.Pose,
						{ X(gestureBoundingBox.Size), Y(gestureBoundingBox.Size), Length::from_value(numeric_limits<double>::infinity()) }
					)
				)
			)
			{
				mPushes.erase(push);
				SetPosition(X(poseOld.Position), Y(poseOld.Position), mMaxZ);
			}
			else
			{
				auto newZ = Z(poseOld.Position) + pvz;

				if (newZ > mMaxZ)
					release = true;
				else
					SetPosition(X(poseOld.Position), Y(poseOld.Position), clamp(newZ, mMinZ, mMaxZ));
			}
		}
		else
			release = true;

		if (release)
		{
			mPushes.erase(push);
				SetPosition(X(poseOld.Position), Y(poseOld.Position), mMaxZ);
		}
	}
}
