#include "SkeletonController.hpp"

using namespace std;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Input;
using namespace Unicorn::Xr::Input::Skeletons;
using namespace Unicorn::Sdk::Simulator::Controllers;

SkeletonController::SkeletonController() :
	Controller
	(
		Controller::ControllerBuilder()
			//.AddField()
	)
{
}

void SkeletonController::SetOrigin(Space space)
{
	return mSkeleton.GetSpaceOrigin()->Update(space, SpaceRelation::GetIdentity());
}

const Skeleton &SkeletonController::GetSkeleton() const
{
	return mSkeleton;
}
