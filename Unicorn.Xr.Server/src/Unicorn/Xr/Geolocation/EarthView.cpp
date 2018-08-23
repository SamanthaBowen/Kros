#define BOOST_BIND_NO_PLACEHOLDERS

#include "EarthView.hpp"

using namespace std;
using namespace std::placeholders;

using namespace boost::qvm;
using namespace boost::units;

using namespace Unicorn::Aux::Geolocation;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Geolocation;

EarthView::EarthView(const shared_ptr<Earth> &earth, const shared_ptr<Measurer> &originMeasurer) :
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
