#define BOOST_BIND_NO_PLACEHOLDERS

#include "GeolocationStatus.hpp"

#include <Unicorn/Xr/Sources/AdapterSource.hpp>
#include <Unicorn/Xr/Sources/PropertySource.hpp>
#include <Unicorn/Xr/Sources/SubpropertySource.hpp>
#include <Unicorn/Xr/Widgets/Features/Label.hpp>

#include "Unicorn/Sdk/Simulator/Reference/Colors.hpp"

using namespace std;
using namespace std::placeholders;
using namespace Unicorn::Utils::Text;
using namespace Unicorn::Aux::Geolocation;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Sources;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Features;

using namespace Unicorn::Sdk::Simulator::Mockups;
using namespace Unicorn::Sdk::Simulator::Mockups::Statuses;
using namespace Unicorn::Sdk::Simulator::Reference;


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

GeolocationStatus::GeolocationStatus(shared_ptr<Measurer> geolocationMeasurer) :
	StatusSection("Geolocation Status", MediumSeaGreen),
	mGeolocationMeasurer(move(geolocationMeasurer)),
	mGrid(make_unique<Grid2dContainer>())
{
	{
		const auto statusSource =
			make_shared<PropertySource<Status>>
			(
				bind(&Measurer::GetStatus, mGeolocationMeasurer),
				nullptr,
				bind(&Measurer::AddStatusChangedHandler<const PropertySource<Status>::ValueChangedHandler &>, mGeolocationMeasurer, _1)
			);

		auto latitudeSource =
			make_shared<SubpropertySource<Status, utf8>>
			(
				statusSource, [](const auto &obj) { return ToString(obj.GetLocation().GetLatitude()); }, nullptr
			);
		auto longitudeSource =
			make_shared<SubpropertySource<Status, utf8>>
			(
				statusSource, [](const auto &obj) { return ToString(obj.GetLocation().GetLongitude()); }, nullptr
			);
		auto altitudeSource =
			make_shared<SubpropertySource<Status, utf8>>
			(
				statusSource, [](const auto &obj) { return ToString(obj.GetLocation().GetAltitude()); }, nullptr
			);
		auto headingSource =
			make_shared<SubpropertySource<Status, utf8>>
			(
				statusSource, [](const auto &obj) { return ToString(obj.GetCompassOrientation().GetHeading()); }, nullptr
			);
		auto pitchSource =
			make_shared<SubpropertySource<Status, utf8>>
			(
				statusSource, [](const auto &obj) { return ToString(obj.GetCompassOrientation().GetPitch()); }, nullptr
			);
		auto rollSource =
			make_shared<SubpropertySource<Status, utf8>>
			(
				statusSource, [](const auto &obj) { return ToString(obj.GetCompassOrientation().GetRoll()); }, nullptr
			);

		// TODO: Have GridContainers use Styling::Gravity/GravitySpec instead of Layout::Alignment.
		// TODO: Allowing labels to accept measurement types like plane angles and length would be cool.
		mGrid->AddWidget(make_unique<Label>("ltl", "Latitude: "), { 0, 0 }, Layout::Alignment::TextStartCenter);
		mGrid->AddWidget(make_unique<Label>(move(latitudeSource)), { 1, 0 }, Layout::Alignment::TextEndCenter);
		mGrid->AddWidget(make_unique<Label>("lnl", "Longitude: "), { 0, 1 }, Layout::Alignment::TextStartCenter);
		mGrid->AddWidget(make_unique<Label>(move(longitudeSource)), { 1, 1 }, Layout::Alignment::TextEndCenter);
		mGrid->AddWidget(make_unique<Label>("all", "Altitude: "), { 0, 2 }, Layout::Alignment::TextStartCenter);
		mGrid->AddWidget(make_unique<Label>(move(altitudeSource)), { 1, 2 }, Layout::Alignment::TextEndCenter);
		mGrid->AddWidget(make_unique<Label>("hdl", "Heading: "), { 0, 3 }, Layout::Alignment::TextStartCenter);
		mGrid->AddWidget(make_unique<Label>(move(headingSource)), { 1, 3 }, Layout::Alignment::TextEndCenter);
		mGrid->AddWidget(make_unique<Label>("ptl", "Pitch: "), { 0, 4 }, Layout::Alignment::TextStartCenter);
		mGrid->AddWidget(make_unique<Label>(move(pitchSource)), { 1, 4 }, Layout::Alignment::TextEndCenter);
		mGrid->AddWidget(make_unique<Label>("rll", "Roll: "), { 0, 5 }, Layout::Alignment::TextStartCenter);
		mGrid->AddWidget(make_unique<Label>(move(rollSource)), { 1, 5 }, Layout::Alignment::TextEndCenter);
	}

	SetInnerWidget(mGrid.get());
}
