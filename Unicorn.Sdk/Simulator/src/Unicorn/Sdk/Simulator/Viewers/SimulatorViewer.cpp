#include "Viewer.hpp"

#include <Unicorn/Aux/Geolocation/Measurers/FixedMeasurer.hpp>
#include <Unicorn/Xr/Geolocation/EarthView.hpp>
#include <Unicorn/Xr/Geolocation/TrackedEntityMeasurer.hpp>

using namespace std;
using namespace boost::units;
using namespace Unicorn::Aux::Geolocation;

using namespace Unicorn::Xr::Geolocation;

using namespace Unicorn::Sdk::Simulator::Viewers;

Viewer::Viewer(const shared_ptr<Earth> &earth) :
	Viewers::Viewer("Simulator Viewer", earth)
{
}

Viewer::Viewer(const Utils::Text::utf8 &name, const shared_ptr<Earth> &earth) :
	Xr::Viewer(name)
{
	// Nintendo NY (10 Rockefeller Plaza, New York, NY 10020)
	const auto geoNyNintendo = Wgs(40.758077*degree::degrees, -73.979443*degree::degrees);

	const auto fixedOrigin = make_shared<FixedMeasurer>(Status(geoNyNintendo));
	mGeolocationMeasurer = make_shared<TrackedEntityMeasurer>(fixedOrigin, yield_shared(this));

	AddChild(yield_shared(new EarthView(earth, mGeolocationMeasurer)));
}

shared_ptr<Measurer> Viewer::GetGeolocationMeasurer()
{
	return mGeolocationMeasurer;
}
