#include "SkeletonController.hpp"

using namespace std;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Input;
using namespace Kros::XrUi::Input::Skeletons;
using namespace Kros::Sdk::Simulator::Controllers;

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
