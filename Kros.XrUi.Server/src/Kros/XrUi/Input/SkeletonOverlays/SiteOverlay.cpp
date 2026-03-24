/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#define BOOST_BIND_NO_PLACEHOLDERS

#include "SiteOverlay.hpp"

#include "Kros/XrUi/detail/Parts/Cube.hpp"
#include "Kros/XrUi/Input/Skeletons/Joint.hpp"
#include "Kros/XrUi/Reference/MeasurementUnits.hpp"

using namespace std;
using namespace std::placeholders;
using namespace boost::qvm;

using namespace Kros::XrUi::detail;
using namespace Kros::XrUi::detail::Parts;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Input::Skeletons;
using namespace Kros::XrUi::Input::SkeletonOverlays;
using namespace Kros::XrUi::Reference;
using namespace Kros::XrUi::Styling;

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
