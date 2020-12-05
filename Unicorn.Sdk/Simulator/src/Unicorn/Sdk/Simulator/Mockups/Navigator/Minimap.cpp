#define BOOST_BIND_NO_PLACEHOLDERS

#include "Minimap.hpp"

#include <cmath>
#include <boost/units/cmath.hpp>
#include <boost/units/quantity.hpp>

#include <Unicorn/Xr/Graphics/detail/FreeImagePicture.hpp>
#include <Unicorn/Xr/Graphics/detail/OpencvPicture.hpp>
#include <Unicorn/Xr/Reference/Metric.hpp>
#include <Unicorn/Xr/Styling/SolidColorMaterial.hpp>

#include "MiniPathSegment.hpp"

using namespace std;
using namespace std::placeholders;

using namespace boost::qvm;
using namespace boost::units;

using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Aux::Geolocation;
using namespace Unicorn::Aux::Graphics::Colors;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::detail;
using namespace Unicorn::Xr::detail::Parts;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Gestures;
using namespace Unicorn::Xr::Graphics;
using namespace Unicorn::Xr::Reference;
using namespace Unicorn::Xr::Sources;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Features;
using namespace Unicorn::Xr::Styling;

using namespace Unicorn::Sdk::Simulator::Mockups::Navigator;

Minimap::Minimap(const shared_ptr<Measurer> &measurer, bool centeredOnYou) :
	Widget("Minimap"),
	mMeasurer(measurer),
	mCenteredOnYou(centeredOnYou),
	mMapOrigin(Wgs(40.758077*degree::degrees, -73.979443*degree::degrees)) // Nintendo NY (10 Rockefeller Plaza, New York, NY 10020)
{
	mYou = AddChildUnowned(make_unique<IsoscelesTriangularPrism>(vec<Length, 3>{ 0.5*cm, 1*cm, 0.5*cm }));
	mMap = AddChildUnowned(make_unique<Map>());

	// 38/cm is a metric approximation of 96/in.
	//auto picture = make_shared<Graphics::detail::FreeImagePicture>("data/Unicorn-Minimap-Test.png");
	auto picture = make_shared<Graphics::detail::OpencvPicture>("data/Unicorn-Minimap-Test.png", 38.0/cm);\

	mPictureView = mMap->AddChildUnowned(make_unique<PictureView>(picture));
	mPictureView->SetUpscaleMode(PictureView::ScaleMode::Fill);
	mPictureView->SetSize(8*cm, 8*cm, 1*cm);

	SetSize(8*cm, 8*cm, 1*cm);

	mStatusChangedConnection =
		mMeasurer->AddStatusChangedHandler
		(
			bind(&Minimap::HandleStatusChanged, this, _2)
		);
	
	mYou->SetMaterial(SolidColorMaterial(0.0, 0.0, 1.0));
}

namespace
{
	//constexpr auto scalePerDegree = cm/0.00001;
	//constexpr auto scalePerDegree = cm/0.0001;
	constexpr auto scalePerDegree = 8*cm/(0.000075 * degree::degrees);
}

void Minimap::AddPath(const Location &start, const Location &end)
{
	const auto startLon = start.GetLongitude();
	const auto startLat = start.GetLatitude();

	const auto deltaLon = end.GetLongitude() - startLon;
	const auto deltaLat = end.GetLatitude() - startLat;

	const auto segment = make_shared<MiniPathSegment>(sqrt(deltaLon*deltaLon + deltaLat*deltaLat) * scalePerDegree);
	mMap->AddChild(segment);
	segment->SetOrientation(rotz_quat(double(quantity<si::plane_angle>(atan2(-deltaLon, deltaLat)) / si::radians)));

	const Length x = (startLon + deltaLon/2 - mMapOrigin.GetLongitude()) * scalePerDegree;
	const Length y = (startLat + deltaLat/2 - mMapOrigin.GetLatitude()) * scalePerDegree;
	segment->SetPosition(x, y, 0*m);
}

void Minimap::HandleStatusChanged(const Status &newStatus)
{
	const double headingInRadians = quantity<si::plane_angle>(-newStatus.GetCompassOrientation().GetHeading()) / si::radians;
	mYou->SetOrientation(rotz_quat(headingInRadians));

	const Length x = (newStatus.GetLocation().GetLongitude() - mMapOrigin.GetLongitude()) * scalePerDegree;
	const Length y = (newStatus.GetLocation().GetLatitude() - mMapOrigin.GetLatitude()) * scalePerDegree;
	const vec<Length, 3> offset = { x, y, 0.0*m };

	if (mCenteredOnYou)
		mMap->SetPosition(-offset);
	else
		mYou->SetPosition(offset);
}
