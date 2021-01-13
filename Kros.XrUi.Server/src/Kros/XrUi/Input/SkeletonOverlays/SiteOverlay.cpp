#define BOOST_BIND_NO_PLACEHOLDERS

#include "SiteOverlay.hpp"

#include "Unicorn/Xr/detail/Parts/Cube.hpp"
#include "Unicorn/Xr/Input/Skeletons/Joint.hpp"
#include "Unicorn/Xr/Reference/Metric.hpp"

using namespace std;
using namespace std::placeholders;
using namespace boost::qvm;

using namespace Unicorn::Xr::detail;
using namespace Unicorn::Xr::detail::Parts;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Input::Skeletons;
using namespace Unicorn::Xr::Input::SkeletonOverlays;
using namespace Unicorn::Xr::Reference;
using namespace Unicorn::Xr::Styling;

SiteOverlay::SiteOverlay(const Site *site) :
	StylableEntity("Skeleton Site"),
	mSite(site),
	mCube(AddChildUnowned(make_unique<Cube>(1*cm, 1*cm, 1*cm)))
{
	if (const Joint *joint = dynamic_cast<const Joint *>(site))
	{
		mBendChangedConnection =
			joint->GetBendVariable()->AddValueChangedHandler
			(
				bind(&SiteOverlay::HandleBendChanged, this, _1, _2)
			);
	}
}

SiteOverlay::~SiteOverlay()
{
}

void SiteOverlay::HandleParentChanged(Entity *oldParent, Entity *newParent)
{
	mSpaceRelationChangedConnection =
		mSite->GetSpace().AddRelationChangedHandler
		(
			newParent->GetSpace(),
			bind(&SiteOverlay::HandleSpaceRelationChanged, this, _1, _2)
		);

	HandleSpaceRelationChanged(SpaceRelation::GetNoRelation(), mSite->GetSpace().RelativeTo(newParent->GetSpace()));
}

void SiteOverlay::HandleEffectiveStyleChanged(const Style &oldStyle, const Style &newStyle)
{
	// TODO: Use Style Material instead and use Type Selector?
	mCube->SetMaterial(newStyle.Model.AccentMaterial);
}

void SiteOverlay::HandleBendChanged(const quat<double> &oldBend, const quat<double> &newBend)
{
	const quat<double> halfway = slerp(identity_quat<double>(), newBend, 0.5);
	mCube->SetOrientation(halfway);
}

void SiteOverlay::HandleSpaceRelationChanged
(
	const SpaceRelation &oldRelation,
	const SpaceRelation &newRelation
)
{
	// NOTE: This will be broken if the parent changes.

	if (const auto newPose = newRelation.GetPose())
	{
		SetPose(*newPose);
		SetSpecifiedIsPresented(true);
	}
	else
		SetSpecifiedIsPresented(false);
}
