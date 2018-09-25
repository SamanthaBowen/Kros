#define BOOST_BIND_NO_PLACEHOLDERS

#include <cmath>

#include "Compass.hpp"

#include "Unicorn/Xr/detail/Parts/IsoscelesTriangularPrism.hpp"
#include "Unicorn/Xr/Geolocation/Earth.hpp"
#include "Unicorn/Xr/Reference/Metric.hpp"
#include "Unicorn/Xr/Widgets/Features/Label.hpp"

using namespace std;
using namespace std::placeholders;

using namespace boost::qvm;
using namespace boost::units;

using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Aux::Geolocation;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::detail;
using namespace Unicorn::Xr::detail::Parts;
using namespace Unicorn::Xr::Flow;
using namespace Unicorn::Xr::Geolocation;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Gestures;
using namespace Unicorn::Xr::Reference;
using namespace Unicorn::Xr::Sources;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Features;

using namespace Unicorn::Sdk::Simulator::Mockups::Navigator;

Compass::Compass(const shared_ptr<Earth> &earth) :
	Compass(earth, yield_shared(new Label("Needle", "↑")))
{
}

Compass::Compass(const shared_ptr<Earth> &earth, shared_ptr<Widget> affixedWidget) :
	Compass(earth, Wgs(90 * degree::degrees, 0 * degree::degrees, 0 * si::meters), affixedWidget)
{
}

Compass::Compass(const shared_ptr<Earth> &earth, const Location &target, shared_ptr<Widget> affixedWidget) :
	Widget("Compass"),
	mEarth(earth),
	mTarget(target),
	mAffixedEntity(AddChild(affixedWidget))
{
	//mAffixedEntity =
	//	AddChild(yield_shared(new IsoscelesTriangularPrism(Material::Blue, { 1*cm, 3*cm, 1*cm })));

	SetIsClipped(true);

	// This will also set the clip bounding box.
	SetSize(8*cm, 8*cm, 1*cm);

	mEarthMovedConnection =
		mEarth->AddAbsolutePoseChangedHandler
		(
			bind(&Compass::HandleEarthMoved, this, _2)
		);
}

Pose Compass::GetTargetPose() const
{
	if (!mTargetPoseCache)
		mTargetPoseCache = Pose(Status(mTarget));

	return *mTargetPoseCache;
}

void Compass::HandleSizeChanged(const Geometry::Size &oldSize, const Geometry::Size &newSize)
{
	SetClipBoundingBox(Box(Pose(), newSize));
}

void Compass::HandleEarthMoved(const Pose &newPose)
{
	const Pose targetPose = newPose.OffsetBy(GetTargetPose());

	const auto offset = targetPose.RelativeTo(GetAbsolutePose()).Position;
	const double angle = atan2(double(-X(offset) / si::meters), double(-Z(offset) / si::meters));

	mAffixedEntity->SetOrientation(rotz_quat(angle));
}
