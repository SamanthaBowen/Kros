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

#include "VrGameActivity.hpp"

#include <Kros/Utils/Math/Constants.hpp>
#include <Kros/XrUi/Reference/Colors.hpp>

#include "Kros/Sdk/Simulator/Mockups/VrGame/VrGameLayer.hpp"

using namespace std;
using namespace std::placeholders;
using namespace boost::qvm;
using namespace boost::units;
using namespace Kros::Utils::Math;
using namespace Kros::Utils::Geometry;
using namespace Kros::XrUi::Reference;
using namespace Kros::XrUi::Geometry;

using namespace Kros::Sdk::Simulator::Mockups;
using namespace Kros::Sdk::Simulator::Mockups::Activities;
using namespace Kros::Sdk::Simulator::Mockups::VrGame;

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
