#include <cmath>
#include <limits>

#include <boost/algorithm/clamp.hpp>
#include <boost/qvm/quat_operations.hpp>

#include "Unicorn/Xr/Gestures/Grab.hpp"
#include "Unicorn/Xr/Gestures/Push.hpp"
#include "Unicorn/Xr/Gestures/RelativeGrab.hpp"
#include "Unicorn/Xr/Gestures/RelativePush.hpp"

#include "ButtonBlock.hpp"

using namespace std;

using namespace boost::algorithm;
using namespace boost::qvm;
using namespace boost::signals2;

using namespace Unicorn::Utils;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::detail;
using namespace Unicorn::Xr::detail::Parts;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Gestures;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::detail;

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

ButtonBlock::PushInfo::PushInfo(const shared_ptr<RelativePush> &relative, connection &&boxChangedConnection, connection &&unmadeConnection) :
	Relative(relative),
	BoxChangedConnection(move(boxChangedConnection)),
	UnmadeConnection(move(unmadeConnection))
{
}

ButtonBlock::ButtonBlock() :
	Widget("Button Block"),
	mMinZ(),
	mMaxZ(),
	mCube(AddChildUnowned(make_unique<Cube>())),
	mIsHighlighted(false)
{
}

bool ButtonBlock::GetGrabTargetable() const
{
	return true;
}

bool ButtonBlock::GetPushTargetable() const
{
	return true;
}

bool ButtonBlock::GetHighlighted() const
{
	return mIsHighlighted;
}

void ButtonBlock::SetHighlighted(bool highlighted)
{
	mIsHighlighted = highlighted;

	// TODO: Use Styling material with Pseudotags

	if (mIsHighlighted)
		mCube->SetMaterial(GetTheme()->GetMaterial(Material::Highlighted));
	else
		mCube->SetMaterial(GetTheme()->GetMaterial(Material::Regular));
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

void ButtonBlock::HandleThemeChanged()
{
	if (mIsHighlighted)
		mCube->SetMaterial(GetTheme()->GetMaterial(Material::Highlighted));
	else
		mCube->SetMaterial(GetTheme()->GetMaterial(Material::Regular));
}

void ButtonBlock::HandleSizeChanged(const Size &oldSize, const Size &newSize)
{
	mCube->SetSize(newSize);
}

void ButtonBlock::HandleGrabStarted(const shared_ptr<Grab> &grab)
{
	shared_ptr<RelativeGrab> relative = make_shared<RelativeGrab>(grab, GetParent());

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
		shared_ptr<RelativePush> relative = make_shared<RelativePush>(push, GetParent());

		auto pv = relative->GetBox().RelativeTo(GetPose()).Penetrates(GetGestureBoundingBox());

		// Check if the push direction is forward and we are pushing on the front.
		if (pv and (Z(relative->GetDirection()) < 0.0) and (Z(*pv) < zeroLength))
		{
			mPushes.emplace
			(
				piecewise_construct,
				make_tuple(push),
				make_tuple
				(
					relative,
					relative->AddBoxChangedHandler
					(
						[this, relative](auto &&o, auto &&n)
						{
							HandlePushBoxChanged(relative, o, n);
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

void ButtonBlock::HandlePushEnded(const shared_ptr<Push> &push)
{
}

void ButtonBlock::HandleGrabMoved(const shared_ptr<Gestures::RelativeGrab> &grab, const Pose &grabPoseOld, const Pose &grabPoseNew)
{
	bool activeGrab = true;
	const auto grabZNew = Z(grabPoseNew.Position);
	auto zOld = Z(grabPoseOld.Position);
	auto zNew = grabZNew;

	for (auto &&grabCannidatePair : mGrabs)
	{
		auto &cannidate = grabCannidatePair.second.Relative;

		if (cannidate != grab)
		{
			const auto cannidateZ = Z(cannidate->GetPose().Position);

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

	if (!activeGrab && (grabZNew < mMinZ || mMaxZ < grabZNew))
		mGrabs.erase(grab->GetAbsolute());
	else
		mGrabs.at(grab->GetAbsolute()).Travel = travel;

	const auto &positionOld = GetPosition();

	SetPosition(X(positionOld), Y(positionOld), clamp(mMaxZ + travel, mMinZ, mMaxZ));
}

void ButtonBlock::HandlePushBoxChanged(const shared_ptr<RelativePush> &push, const Box &pushBoxOld, const Box &pushBoxNew)
{
	// Prioritize grabs and drop all pushes.
	if (mGrabs.size())
		mPushes.clear();
	else
	{
		const auto &poseOld = GetPose();
		const auto &pushBoxNewR = pushBoxNew.RelativeTo(poseOld);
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
			mPushes.erase(push->GetAbsolute());
			SetPosition(X(poseOld.Position), Y(poseOld.Position), mMaxZ);
		}
		else
		{
			auto newZ = Z(poseOld.Position) + pvz;

			if (newZ > mMaxZ)
			{
				mPushes.erase(push->GetAbsolute());
				SetPosition(X(poseOld.Position), Y(poseOld.Position), mMaxZ);
			}
			else
				SetPosition(X(poseOld.Position), Y(poseOld.Position), clamp(newZ, mMinZ, mMaxZ));
		}
	}
}
