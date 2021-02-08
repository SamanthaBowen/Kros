#define BOOST_BIND_NO_PLACEHOLDERS

#include "Joint.hpp"

using namespace std;
using namespace std::placeholders;
using namespace boost::qvm;
using namespace Kros::Aux::Input;
using namespace Kros::Aux::Input::Variables;

using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Input::Skeletons;

Joint::Joint() :
	mBone(nullptr),
	mAutoBendVariable(make_shared<StorageVariable<quat<double>>>()),
	mBendVariable(make_shared<WrapperVariable<const quat<double>>>(mAutoBendVariable))
{
}

shared_ptr<Variable<const quat<double>>> Joint::GetBendVariable() const
{
	return mBendVariable;
}

void Joint::SetBendInnerVariable(shared_ptr<Variable<const quat<double>>> bendVariable)
{
	mBendVariable->SetInnerVariable(move(bendVariable));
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
