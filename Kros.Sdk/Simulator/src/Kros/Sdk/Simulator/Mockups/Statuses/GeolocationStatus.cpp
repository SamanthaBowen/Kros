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

#include "GeolocationStatus.hpp"

#include <Kros/XrUi/Reference/Colors.hpp>
#include <Kros/XrUi/Sources/AdapterSource.hpp>
#include <Kros/XrUi/Sources/PropertySource.hpp>
#include <Kros/XrUi/Sources/SubpropertySource.hpp>
#include <Kros/XrUi/Sources/FramePolledPropertySource.hpp>
#include <Kros/XrUi/Widgets/Features/Label.hpp>
#include <Kros/XrUi/Widgets/Features/ScalarField.hpp>

using namespace std;
using namespace std::placeholders;
using namespace boost::units;
using namespace Kros::Utils::Text;
using namespace Kros::Aux::Geolocation;

using namespace Kros::XrUi;
using namespace Kros::XrUi::Reference;
using namespace Kros::XrUi::Sources;
using namespace Kros::XrUi::Widgets;
using namespace Kros::XrUi::Widgets::Containers;
using namespace Kros::XrUi::Widgets::Features;

using namespace Kros::Sdk::Simulator::Mockups;
using namespace Kros::Sdk::Simulator::Mockups::Statuses;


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
		/*
		const auto statusSource =
			make_shared<PropertySource<Status>>
			(
				bind(&Measurer::GetStatus, mGeolocationMeasurer),
				nullptr,
				bind(&Measurer::AddStatusChangedHandler<const PropertySource<Status>::ValueChangedHandler &>, mGeolocationMeasurer, _1)
			);
		*/

		const auto statusSource =
			make_shared<FramePolledPropertySource<Status>>(bind(&Measurer::GetStatus, mGeolocationMeasurer));
		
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
