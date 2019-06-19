#define BOOST_BIND_NO_PLACEHOLDERS

#include "Joint.hpp"

using namespace std;
using namespace std::placeholders;
using namespace boost::qvm;
using namespace Unicorn::Aux::Input;

using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Input::Skeletons;

Joint::Joint() :
	mBone(nullptr),
	mAutoBendState(make_shared<StorageState<quat<double>>>()),
	mBendState(mAutoBendState)
{
}

shared_ptr<State<const quat<double>>> Joint::GetBendState() const
{
	return mBendState;
}

void Joint::SetBendState(shared_ptr<State<const quat<double>>> bendState)
{
	mBendState = bendState;
}

void Joint::SetBone(Bone *bone)
{
	mBone = bone;

	mBoneSpaceRelationChangedConnection =
		mBone->GetMidpointSpace().AddRelationChangedHandler
		(
			GetSpace(), bind(&Joint::HandleBoneSpaceRelationChanged, this, _1, _2)
		);
}

void Joint::HandleBoneSpaceRelationChanged(const SpaceRelation &oldRelation, const SpaceRelation &newRelation)
{
	if (const auto newOrientation = newRelation.Orientation)
		mAutoBendState->SetValue(*newOrientation);
	else
		mAutoBendState->SetValue(identity_quat<double>());
}
