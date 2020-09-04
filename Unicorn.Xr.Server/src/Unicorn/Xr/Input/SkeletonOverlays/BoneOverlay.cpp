#define BOOST_BIND_NO_PLACEHOLDERS

#include "BoneOverlay.hpp"

#include "Unicorn/Xr/detail/Parts/Cube.hpp"
#include "Unicorn/Xr/Reference/Metric.hpp"

using namespace std;
using namespace std::placeholders;

using namespace Unicorn::Xr::detail;
using namespace Unicorn::Xr::detail::Parts;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Input::Skeletons;
using namespace Unicorn::Xr::Input::SkeletonOverlays;
using namespace Unicorn::Xr::Reference;
using namespace Unicorn::Xr::Styling;

BoneOverlay::BoneOverlay(const Bone *bone) :
	StylableEntity("Skeleton Bone"),
	mBone(bone),
	mCube(AddChildUnowned(make_unique<Cube>()))
{
	mBone->GetLengthVariable()->AddValueChangedHandler
	(
		bind(&BoneOverlay::SetLength, this, _2)
	);

	SetLength(mBone->GetLengthVariable()->GetValue());
}

BoneOverlay::~BoneOverlay()
{
}

void BoneOverlay::HandleParentChanged(Entity *oldParent, Entity *newParent)
{
	mSpaceRelationChangedConnection =
		mBone->GetMidpointSpace().AddRelationChangedHandler
		(
			newParent->GetSpace(),
			bind(&BoneOverlay::HandleMidpointSpaceRelationChanged, this, _1, _2)
		);
}

void BoneOverlay::HandleEffectiveStyleChanged(const Style &oldStyle, const Style &newStyle)
{
	// TODO: Use Style Material instead and use Type Selector?
	mCube->SetMaterial(newStyle.Model.AccentMaterial);
}

void BoneOverlay::HandleMidpointSpaceRelationChanged
(
	const SpaceRelation &oldRelation,
	const SpaceRelation &newRelation
)
{
	if (const auto newPose = newRelation.GetPose())
	{
		SetPose(*newPose);
		SetSpecifiedIsPresented(true);
	}
	else
		SetSpecifiedIsPresented(false);
}

void BoneOverlay::SetLength(Length length)
{
	mCube->SetSize({ 1*cm, length, 1*cm });
}
