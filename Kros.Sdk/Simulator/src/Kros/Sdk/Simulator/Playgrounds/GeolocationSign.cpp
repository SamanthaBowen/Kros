#define BOOST_BIND_NO_PLACEHOLDERS

#include "GeolocationSign.hpp"

#include <string>

#include "Kros/XrUi/Sources/AdapterSource.hpp"
#include "Kros/XrUi/Sources/PropertySource.hpp"

using namespace std;
using namespace std::placeholders;
using namespace Kros::Utils::Text;
using namespace Kros::Aux::Geolocation;

using namespace Kros::XrUi;
using namespace Kros::XrUi::Sources;
using namespace Kros::XrUi::Widgets;
using namespace Kros::XrUi::Widgets::Features;
using namespace Kros::XrUi::Tests;

// TODO: Move to printing utilities.
namespace
{
	string ToString(boost::units::quantity<boost::units::degree::plane_angle> angle)
	{
		return std::to_string(angle / boost::units::degree::degrees) + "°";
	}

	string ToString(boost::units::quantity<boost::units::si::length> length)
	{
		return std::to_string(length / boost::units::si::meters) + "m";
	}
}

GeolocationSign::GeolocationSign(const shared_ptr<Measurer> &geolocationMeasurer) :
	Label
	(
		"Geolocation Sign",
		shared_ptr<Source<utf8>>(nullptr)
	),
	mGeolocationMeasurer(geolocationMeasurer)
{
	SetSource
	(
		make_shared<AdapterSource<utf8>>
		(
			static_pointer_cast<Source<Status>>
			(
				std::make_shared<PropertySource<Status>>
				(
					bind(&Measurer::GetStatus, mGeolocationMeasurer),
					nullptr,
					bind(&Measurer::AddStatusChangedHandler<const PropertySource<Status>::ValueChangedHandler &>, mGeolocationMeasurer, _1)
				)
			),
			[](auto &&status) -> utf8
			{
				const auto &location = status.GetLocation();
				const auto &compassOrientation = status.GetCompassOrientation();

				return
					"("
					"lat=" + ToString(location.GetLatitude()) + ", "
					"lon=" + ToString(location.GetLongitude()) + ", "
					"alt=" + ToString(location.GetAltitude()) +
					")\n"
					/*
					"("
					"x=" + std::to_string(location.GetXInMeters()) + "m" ", "
					"y=" + std::to_string(location.GetYInMeters()) + "m" ", "
					"z=" + std::to_string(location.GetZInMeters()) + "m"
					")\n"
					*/
					"("
					"head=" + ToString(compassOrientation.GetHeading()) + ", "
					"ptch=" + ToString(compassOrientation.GetPitch()) +  ", "
					"roll=" + ToString(compassOrientation.GetRoll()) +
					")";
			},
			nullptr
		)
	);
}
