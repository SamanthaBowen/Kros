#include <cmath>

#include <boost/algorithm/clamp.hpp>
#include <boost/qvm/quat_operations.hpp>

#include "../../Gestures/Grab.hpp"
#include "../../Gestures/Push.hpp"
#include "../../Gestures/RelativeGrab.hpp"

#include "../../Parts/Cube.hpp"

#include "ButtonBlock.hpp"

using namespace std;

using namespace boost::algorithm;
using namespace boost::qvm;

using namespace Unicorn::Utils;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Gestures;
using namespace Unicorn::Xr::Parts;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::detail;

ButtonBlock::GrabInfo::GrabInfo(const std::shared_ptr<Gestures::RelativeGrab> &relative, boost::signals2::connection &&moveConnection) :
	Relative(relative),
	Travel(0),
	MoveConnection(move(moveConnection))
{
}

ButtonBlock::ButtonBlock() :
	Widget("Button Block"),
	mMinZ(),
	mMaxZ(),
	mCube(AddChild(yield_shared(new Cube())))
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
	return mCube->GetHighlighted();
}

void ButtonBlock::SetHighlighted(bool highlighted)
{
	mCube->SetHighlighted(highlighted);
}

double ButtonBlock::GetMinZ() const
{
	return mMinZ;
}

void ButtonBlock::SetMinZ(double minZ)
{
	mMinZ = minZ;
}

double ButtonBlock::GetMaxZ() const
{
	return mMaxZ;
}

void ButtonBlock::SetMaxZ(double maxZ)
{
	mMaxZ = maxZ;
}

void ButtonBlock::CancelAllGestures()
{
	mGrabs.clear();
	mPushes.clear();
}

void ButtonBlock::HandleSizeChanged(const vec<double, 3> &oldSize, const vec<double, 3> &newSize)
{
	mCube->SetSize(newSize);
}

void ButtonBlock::HandleGrabStarted(shared_ptr<Grab> grab)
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

void ButtonBlock::HandleGrabEnded(shared_ptr<Grab> grab)
{
	mGrabs.erase(grab);

	if (!mGrabs.size())
	{
		const auto &positionOld = GetPosition();

		SetPosition(X(positionOld), Y(positionOld), mMaxZ);
	}
}

void ButtonBlock::HandlePushStarted(shared_ptr<Push> push)
{
}

void ButtonBlock::HandlePushEnded(shared_ptr<Push> push)
{
}

void ButtonBlock::HandleGrabMoved(const shared_ptr<Gestures::RelativeGrab> &grab, const Pose &grabPoseOld, const Pose &grabPoseNew)
{
	bool activeGrab = true;
	double grabZNew = Z(grabPoseNew.Position);
	double zOld = Z(grabPoseOld.Position);
	double zNew = grabZNew;

	for (auto &&grabCannidatePair : mGrabs)
	{
		auto &cannidate = grabCannidatePair.second.Relative;

		if (cannidate != grab)
		{
			double cannidateZ = Z(cannidate->GetPose().Position);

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

	double travel = mGrabs.at(grab->GetAbsolute()).Travel + zNew - zOld;

	if (!activeGrab && (grabZNew < mMinZ || mMaxZ < grabZNew))
		mGrabs.erase(grab->GetAbsolute());
	else
		mGrabs.at(grab->GetAbsolute()).Travel = travel;

	const auto &positionOld = GetPosition();

	SetPosition(X(positionOld), Y(positionOld), clamp(mMaxZ + travel, mMinZ, mMaxZ));
}
