#include "VrGameActivity.hpp"

#include <Unicorn/Utils/Math/Constants.hpp>

#include "Unicorn/Sdk/Simulator/Reference/Colors.hpp"
#include "Unicorn/Sdk/Simulator/Mockups/VrGame/VrGameLayer.hpp"

using namespace std;
using namespace boost::qvm;
using namespace Unicorn::Utils::Math;
using namespace Unicorn::Utils::Geometry;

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
	mWorld(move(world))
{
}

void VrGameActivity::HandleWindowChanged(ActivityWindow *oldWindow, ActivityWindow *newWindow)
{
	const auto viewer = newWindow->GetStation()->GetViewer();

	if (const auto skeleton = viewer->GetSkeleton())
	{
		mPalmMoved =
			skeleton->RightArm.Hand.Palm.Center.GetSpace().AddRelationChangedHandler
			(
				viewer->GetStageSpace(),
				[this](const auto o, const auto n)
				{
					if (const auto pose = n.GetPose())
						mWorld->GetPlayerSword()->SetPose(Pose(pose->Position, pose->Orientation * rotz_quat(quarter_tau) * rotx_quat(-tau * 20.0 / 360.0)));
				}
			);
	}
	else
		mPalmMoved.disconnect();
}
