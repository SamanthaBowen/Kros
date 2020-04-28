#define BOOST_BIND_NO_PLACEHOLDERS

#include "GeolocationStatus.hpp"

#include <Unicorn/Xr/Sources/AdapterSource.hpp>
#include <Unicorn/Xr/Sources/PropertySource.hpp>

#include "Unicorn/Sdk/Simulator/Reference/Colors.hpp"

using namespace std;
using namespace std::placeholders;
using namespace Unicorn::Utils::Text;
using namespace Unicorn::Aux::Geolocation;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Sources;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Features;

using namespace Unicorn::Sdk::Simulator::Mockups;
using namespace Unicorn::Sdk::Simulator::Mockups::Statuses;
using namespace Unicorn::Sdk::Simulator::Reference;

GeolocationStatus::GeolocationStatus(shared_ptr<Measurer> geolocationMeasurer) :
	StatusSection("Geolocation Status", MediumSeaGreen),
	mGeolocationMeasurer(move(geolocationMeasurer)),
	mLabel(make_unique<Label>())
{
	mLabel->SetSource
	(
		make_shared<AdapterSource<utf8>>
		(
			static_pointer_cast<Source<Status>>
			(
				make_shared<PropertySource<Status>>
				(
					bind(&Measurer::GetStatus, mGeolocationMeasurer),
					nullptr,
					bind(&Measurer::AddStatusChangedHandler<const PropertySource<Status>::ValueChangedHandler &>, mGeolocationMeasurer, _1)
				)
			),
			[](auto &&status) -> utf8
			{
				const auto &location = status.GetLocation();
				const auto &orientation = status.GetOrientation();

				return
					"("
					"lat=" + std::to_string(location.GetLatitudeInDegrees()) + "°" ", "
					"lon=" + std::to_string(location.GetLongitudeInDegrees()) + "°" ", "
					"alt=" + std::to_string(location.GetAltitudeInMeters()) + "m"
					")\n"
					/*
					"("
					"x=" + std::to_string(location.GetXInMeters()) + "m" ", "
					"y=" + std::to_string(location.GetYInMeters()) + "m" ", "
					"z=" + std::to_string(location.GetZInMeters()) + "m"
					")\n"
					*/
					"("
					"head=" + std::to_string(orientation.GetHeadingInDegrees()) + "°" ", "
					"ptch=" + std::to_string(orientation.GetPitchInDegrees()) + "°" ", "
					"roll=" + std::to_string(orientation.GetRollInDegrees()) + "°"
					")";
			},
			nullptr
		)
	);

	SetInnerWidget(mLabel.get());
}
