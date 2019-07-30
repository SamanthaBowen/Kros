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
	mAutoBendVariable(make_shared<StorageVariable<quat<double>>>()),
	mBendVariable(mAutoBendVariable)
{
}

shared_ptr<Variable<const quat<double>>> Joint::GetBendVariable() const
{
	return mBendVariable;
}

void Joint::SetBendVariable(shared_ptr<Variable<const quat<double>>> bendVariable)
{
	mBendVariable = bendVariable;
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
		mAutoBendVariable->SetValue(*newOrientation);
	else
		mAutoBendVariable->SetValue(identity_quat<double>());
}
