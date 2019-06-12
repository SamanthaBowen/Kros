#define BOOST_BIND_NO_PLACEHOLDERS

#include "SiteOverlay.hpp"

#include "Unicorn/Xr/detail/Parts/Cube.hpp"
#include "Unicorn/Xr/Reference/Metric.hpp"

using namespace std;
using namespace std::placeholders;

using namespace Unicorn::Xr::detail;
using namespace Unicorn::Xr::detail::Parts;
using namespace Unicorn::Xr::Input::Skeletons;
using namespace Unicorn::Xr::Input::SkeletonOverlays;
using namespace Unicorn::Xr::Reference;

SiteOverlay::SiteOverlay(const Site *site) :
	mSite(site),
	mCube
	(
		AddChildUnowned
		(
			unique_ptr<Cube>(new Cube(Material::Regular, { 1*cm, 1*cm, 1*cm }))
		)
	)
{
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

	HandleSpaceRelationChanged(nullopt, mSite->GetSpace().RelativeTo(newParent->GetSpace()));
}

void SiteOverlay::HandleSpaceRelationChanged
(
	const optional<Pose> &oldRelation,
	const optional<Pose> &newRelation
)
{
	// NOTE: This will be broken if the parent changes.

	if (newRelation)
	{
		SetPose(*newRelation);
		SetSpecifiedVisible(true);
	}
	else
		SetSpecifiedVisible(false);
}
