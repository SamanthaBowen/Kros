#define BOOST_BIND_NO_PLACEHOLDERS

#include "BoneOverlay.hpp"

#include "Kros/XrUi/detail/Parts/Cube.hpp"
#include "Kros/XrUi/Reference/MeasurementUnits.hpp"

using namespace std;
using namespace std::placeholders;

using namespace Kros::XrUi::detail;
using namespace Kros::XrUi::detail::Parts;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Input::Skeletons;
using namespace Kros::XrUi::Input::SkeletonOverlays;
using namespace Kros::XrUi::Reference;
using namespace Kros::XrUi::Styling;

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
