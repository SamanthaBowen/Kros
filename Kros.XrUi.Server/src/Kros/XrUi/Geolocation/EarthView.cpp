#define BOOST_BIND_NO_PLACEHOLDERS

#include "EarthView.hpp"

using namespace std;
using namespace std::placeholders;

using namespace boost::qvm;
using namespace boost::units;

using namespace Kros::Aux::Geolocation;

using namespace Kros::XrUi;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Geolocation;

EarthView::EarthView(Earth *earth, const shared_ptr<Measurer> &originMeasurer) :
	mEarth(AddChild(earth)),
	mOriginMeasurer(originMeasurer),
	mDefaultEarthPose()
{
	mOriginMeasurer->AddStatusChangedHandler
	(
		bind(&EarthView::HandleOriginStatusChanged, this, _2)
	);

	HandleOriginStatusChanged(originMeasurer->GetStatus());
}

void EarthView::HandleOriginStatusChanged(const Status &newStatus)
{
	mEarth->SetPose(mDefaultEarthPose.RelativeTo(Pose(newStatus)));
}
