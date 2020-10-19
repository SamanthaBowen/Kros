#include "VrGameActivity.hpp"

#include <Unicorn/Utils/Math/Constants.hpp>

#include "Unicorn/Sdk/Simulator/Reference/Colors.hpp"
#include "Unicorn/Sdk/Simulator/Mockups/VrGame/VrGameLayer.hpp"

using namespace std;
using namespace std::placeholders;
using namespace boost::qvm;
using namespace boost::units;
using namespace Unicorn::Utils::Math;
using namespace Unicorn::Utils::Geometry;
using namespace Unicorn::Xr::Geometry;

using namespace Unicorn::Sdk::Simulator::Mockups;
using namespace Unicorn::Sdk::Simulator::Mockups::Activities;
using namespace Unicorn::Sdk::Simulator::Mockups::VrGame;
using namespace Unicorn::Sdk::Simulator::Reference;

VrGameActivity::VrGameActivity(ActivityIntent intent) :
	VrGameActivity(intent, make_shared<World>())
{
}

VrGameActivity::VrGameActivity(ActivityIntent intent, shared_ptr<World> world) :
	VrActivity("VR Game", LimeGreen, intent, make_shared<VrGameLayer>(world)),
	mWorld(move(world)),
	mViewerBowState(BowState::None)
{
}

void VrGameActivity::HandleWindowChanged(ActivityWindow *oldWindow, ActivityWindow *newWindow)
{
	const auto viewer = newWindow->GetStation()->GetViewer();

	mViewerMoved =
		viewer->GetSpace().AddRelationChangedHandler
		(
			viewer->GetStageSpace(),
			bind(&VrGameActivity::HandleViewerMoved, this, _1, _2)
		);

	if (const auto skeleton = viewer->GetSkeleton())
	{
		mViewerPalmMoved =
			skeleton->RightArm.Hand.Palm.Center.GetSpace().AddRelationChangedHandler
			(
				viewer->GetStageSpace(),
				bind(&VrGameActivity::HandleViewerPalmMoved, this, _1, _2)
			);
	}
	else
		mViewerPalmMoved.disconnect();
}

void VrGameActivity::HandleViewerMoved(const SpaceRelation &oldRelation, const SpaceRelation &newRelation)
{
	if (const auto pose = newRelation.GetPose())
	{
		mWorld->GetPlayer()->SetPose(*pose);

		constexpr auto degree = quantity<si::plane_angle>::from_value(tau/360.0);

		constexpr auto rollTolerance = 7.5 * degree;
		constexpr auto yawTolerance = 7.5 * degree;
		constexpr auto pitchUprightMax = 45 * degree;
		constexpr auto pitchUprightMin = -5 * degree;
		constexpr auto pitchBowMax = -45 * degree;
		constexpr auto pitchBowMin = -90 * degree;

		const euler_angle orientation = pose->Orientation;

		if
		(
			abs(orientation.Roll) < rollTolerance and
			abs(orientation.Yaw) < yawTolerance
		)
		{
			if (orientation.Pitch > pitchUprightMax)
				mViewerBowState = BowState::None;
			else if (orientation.Pitch >= pitchUprightMin)
			{
				if (mViewerBowState == BowState::MidbowUpward)
					mWorld->GetRobot()->AcceptPlayerBow();

				mViewerBowState = BowState::Upright;
			}
			else if (orientation.Pitch > pitchBowMax)
			{
				switch (mViewerBowState)
				{
					case BowState::Upright:
						mViewerBowState = BowState::MidbowDownward;
						break;
					case BowState::MidbowDownward:
					case BowState::MidbowUpward:
						break;
					case BowState::Bowed:
						mViewerBowState = BowState::MidbowUpward;
						break;
					case BowState::None:
						break;
				}
			}
			else if (orientation.Pitch >= pitchBowMin)
			{
				switch (mViewerBowState)
				{
					case BowState::Upright:
						mViewerBowState = BowState::None;
						break;
					case BowState::MidbowDownward:
					case BowState::MidbowUpward:
					case BowState::Bowed:
						mViewerBowState = BowState::Bowed;
						break;
					case BowState::None:
						break;
				}
			}
			else
				mViewerBowState = BowState::None;
		}
		else
			mViewerBowState = BowState::None;
	}
	else
		mViewerBowState = BowState::None;
}

void VrGameActivity::HandleViewerPalmMoved(const SpaceRelation &oldRelation, const SpaceRelation &newRelation)
{
	if (const auto pose = newRelation.GetPose())
		mWorld->GetPlayer()->GetSword()->SetPose(Pose(pose->Position, pose->Orientation * rotz_quat(quarter_tau) * rotx_quat(-tau * 20.0 / 360.0)));
}
