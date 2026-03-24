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

#include <cmath>

#include "Compass.hpp"

#include "Kros/XrUi/detail/Parts/IsoscelesTriangularPrism.hpp"
#include "Kros/XrUi/Geolocation/Earth.hpp"
#include "Kros/XrUi/Reference/MeasurementUnits.hpp"
#include "Kros/XrUi/Widgets/Features/Label.hpp"

using namespace std;
using namespace std::placeholders;

using namespace boost::qvm;
using namespace boost::units;

using namespace Kros::Utils;
using namespace Kros::Utils::Text;

using namespace Kros::Aux::Geolocation;

using namespace Kros::XrUi;
using namespace Kros::XrUi::detail;
using namespace Kros::XrUi::detail::Parts;
using namespace Kros::XrUi::Geolocation;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Gestures;
using namespace Kros::XrUi::Reference;
using namespace Kros::XrUi::Sources;
using namespace Kros::XrUi::Widgets;
using namespace Kros::XrUi::Widgets::Features;

using namespace Kros::Sdk::Simulator::Mockups::Navigator;

Compass::Compass(Earth *earth) :
	Compass(earth, make_shared<Label>("Needle", "↑"))
{
}

Compass::Compass(Earth *earth, shared_ptr<Widget> affixedWidget) :
	Compass(earth, Wgs(90 * degree::degrees, 0 * degree::degrees, 0 * si::meters), affixedWidget)
{
}

Compass::Compass(Earth *earth, const Location &target, shared_ptr<Widget> affixedWidget) :
	Widget("Compass"),
	mEarth(earth),
	mTarget(target),
	mAffixedEntity(affixedWidget ? AddChild(affixedWidget) : nullptr)
{
	//mAffixedEntity =
	//	AddChild(make_shared<IsoscelesTriangularPrism>(Material::Blue, { 1*cm, 3*cm, 1*cm }));

	SetIsClipped(true);

	// This will also set the clip bounding box.
	SetSpecifiedSize(8*cm, 8*cm, 1*cm);

	mEarthMovedConnection =
		mEarth->GetSpace().AddRelativePoseChangedHandler
		(
			GetSpace(),
			bind(&Compass::HandleEarthMoved, this, _2)
		);
}

Pose Compass::GetTargetPose() const
{
	if (!mTargetPoseCache)
		mTargetPoseCache = Pose(Status(mTarget));

	return *mTargetPoseCache;
}

void Compass::HandleSizeChanged(const Size &oldSize, const Size &newSize)
{
	SetClipBoundingBox(Box(Pose(), newSize));
}

void Compass::HandleEarthMoved(const optional<Pose> &newPose)
{
	if (newPose)
	{
		const Pose targetPose = newPose->OffsetBy(GetTargetPose());

		const auto offset = targetPose.Position;
		const double angle = atan2(double(-X(offset) / si::meters), double(-Z(offset) / si::meters));

		if (mAffixedEntity)
		{
			mAffixedEntity->SetOrientation(rotz_quat(angle));
			mAffixedEntity->SetSpecifiedIsPresented(true);
		}
	}
	else
	{
		if (mAffixedEntity)
			mAffixedEntity->SetSpecifiedIsPresented(false);
	}
}
