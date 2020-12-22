#define BOOST_BIND_NO_PLACEHOLDERS

#include "GeolocationStatus.hpp"

#include <Unicorn/Xr/Sources/AdapterSource.hpp>
#include <Unicorn/Xr/Sources/PropertySource.hpp>
#include <Unicorn/Xr/Sources/SubpropertySource.hpp>
#include <Unicorn/Xr/Widgets/Features/Label.hpp>
#include <Unicorn/Xr/Widgets/Features/ScalarField.hpp>

#include "Unicorn/Sdk/Simulator/Reference/Colors.hpp"

using namespace std;
using namespace std::placeholders;
using namespace boost::units;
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
	string ToString(quantity<degree::plane_angle> angle)
	{
		return std::to_string(angle / degree::degrees) + "°";
	}

	string ToString(quantity<si::length> length)
	{
		return std::to_string(length / si::meters) + "m";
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
			make_shared<SubpropertySource<Status, double>>
			(
				statusSource, [](const auto &obj) { return obj.GetLocation().GetLatitude() / degree::degrees; }, nullptr
			);
		auto longitudeSource =
			make_shared<SubpropertySource<Status, double>>
			(
				statusSource, [](const auto &obj) { return obj.GetLocation().GetLongitude() / degree::degrees; }, nullptr
			);
		auto altitudeSource =
			make_shared<SubpropertySource<Status, double>>
			(
				statusSource, [](const auto &obj) { return obj.GetLocation().GetAltitude() / si::meters; }, nullptr
			);
		auto headingSource =
			make_shared<SubpropertySource<Status, double>>
			(
				statusSource, [](const auto &obj) { return obj.GetCompassOrientation().GetHeading() / degree::degrees; }, nullptr
			);
		auto pitchSource =
			make_shared<SubpropertySource<Status, double>>
			(
				statusSource, [](const auto &obj) { return obj.GetCompassOrientation().GetPitch() / degree::degrees; }, nullptr
			);
		auto rollSource =
			make_shared<SubpropertySource<Status, double>>
			(
				statusSource, [](const auto &obj) { return obj.GetCompassOrientation().GetRoll() / degree::degrees; }, nullptr
			);

		// TODO: Have GridContainers use Styling::Gravity/GravitySpec instead of Layout::Alignment.
		// TODO: Allowing labels to accept measurement types like plane angles and length would be cool.
		mGrid->AddWidget(make_unique<Label>("Latitude: "), { 0, 0 }, Layout::Alignment::TextStartCenter);
		mGrid->AddWidget(make_unique<ScalarField>(move(latitudeSource)), { 1, 0 }, Layout::Alignment::TextEndCenter);
		mGrid->AddWidget(make_unique<Label>("°"), { 2, 0 }, Layout::Alignment::TextStartCenter);
		mGrid->AddWidget(make_unique<Label>("Longitude: "), { 0, 1 }, Layout::Alignment::TextStartCenter);
		mGrid->AddWidget(make_unique<ScalarField>(move(longitudeSource)), { 1, 1 }, Layout::Alignment::TextEndCenter);
		mGrid->AddWidget(make_unique<Label>("°"), { 2, 1 }, Layout::Alignment::TextStartCenter);
		mGrid->AddWidget(make_unique<Label>("Altitude: "), { 0, 2 }, Layout::Alignment::TextStartCenter);
		mGrid->AddWidget(make_unique<ScalarField>(move(altitudeSource)), { 1, 2 }, Layout::Alignment::TextEndCenter);
		mGrid->AddWidget(make_unique<Label>("m"), { 2, 2 }, Layout::Alignment::TextStartCenter);
		mGrid->AddWidget(make_unique<Label>("Heading: "), { 0, 3 }, Layout::Alignment::TextStartCenter);
		mGrid->AddWidget(make_unique<ScalarField>(move(headingSource)), { 1, 3 }, Layout::Alignment::TextEndCenter);
		mGrid->AddWidget(make_unique<Label>("°"), { 2, 3 }, Layout::Alignment::TextStartCenter);
		mGrid->AddWidget(make_unique<Label>("Pitch: "), { 0, 4 }, Layout::Alignment::TextStartCenter);
		mGrid->AddWidget(make_unique<ScalarField>(move(pitchSource)), { 1, 4 }, Layout::Alignment::TextEndCenter);
		mGrid->AddWidget(make_unique<Label>("°"), { 2, 4 }, Layout::Alignment::TextStartCenter);
		mGrid->AddWidget(make_unique<Label>("Roll: "), { 0, 5 }, Layout::Alignment::TextStartCenter);
		mGrid->AddWidget(make_unique<ScalarField>(move(rollSource)), { 1, 5 }, Layout::Alignment::TextEndCenter);
		mGrid->AddWidget(make_unique<Label>("°"), { 2, 5 }, Layout::Alignment::TextStartCenter);
	}

	SetInnerWidget(mGrid.get());
}
