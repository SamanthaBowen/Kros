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

#include "Minimap.hpp"

#include <cmath>
#include <boost/units/cmath.hpp>
#include <boost/units/quantity.hpp>

#include <Kros/XrUi/Graphics/detail/FreeImagePicture.hpp>
#include <Kros/XrUi/Graphics/detail/OpencvPicture.hpp>
#include <Kros/XrUi/Reference/MeasurementUnits.hpp>
#include <Kros/XrUi/Scenes/Materials/SolidColorMaterial.hpp>

#include "MiniPathSegment.hpp"

using namespace std;
using namespace std::placeholders;

using namespace boost::qvm;
using namespace boost::units;

using namespace Kros::Utils;
using namespace Kros::Utils::Text;

using namespace Kros::Aux::Geolocation;
using namespace Kros::Aux::Graphics::Colors;

using namespace Kros::XrUi;
using namespace Kros::XrUi::detail;
using namespace Kros::XrUi::detail::Parts;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Gestures;
using namespace Kros::XrUi::Graphics;
using namespace Kros::XrUi::Reference;
using namespace Kros::XrUi::Scenes;
using namespace Kros::XrUi::Sources;
using namespace Kros::XrUi::Widgets;
using namespace Kros::XrUi::Widgets::Features;
using namespace Kros::XrUi::Styling;

using namespace Kros::Sdk::Simulator::Mockups::Navigator;

Minimap::Minimap(const shared_ptr<Measurer> &measurer, bool centeredOnYou) :
	Widget("Minimap"),
	mMeasurer(measurer),
	mCenteredOnYou(centeredOnYou),
	mMapOrigin(Wgs(40.758077*degree::degrees, -73.979443*degree::degrees)) // Nintendo NY (10 Rockefeller Plaza, New York, NY 10020)
{
	mYou = AddChildUnowned(make_unique<IsoscelesTriangularPrism>(vec<Length, 3>{ 0.5*cm, 1*cm, 0.5*cm }));
	mMap = AddChildUnowned(make_unique<Map>());

	// 38/cm is a metric approximation of 96/in.
	//auto picture = make_shared<Graphics::detail::FreeImagePicture>("data/Minimap-Test.png");
	auto picture = make_shared<Graphics::detail::OpencvPicture>("data/Minimap-Test.png", 38.0/cm);\

	mPictureView = mMap->AddChildUnowned(make_unique<PictureView>(picture));
	mPictureView->SetUpscaleMode(PictureView::ScaleMode::Fill);

	// TODO: Same size as Minimap?
	mPictureView->SetSpecifiedSize(8*cm, 8*cm, 1*cm);

	SetPreferredSize(8*cm, 8*cm, 1*cm);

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
