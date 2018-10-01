#define BOOST_BIND_NO_PLACEHOLDERS

#include "Minimap.hpp"

#include <cmath>

#include "Unicorn/Xr/detail/Parts/IsoscelesTriangularPrism.hpp"
#include "Unicorn/Xr/Graphics/detail/FreeImagePicture.hpp"
#include "Unicorn/Xr/Graphics/detail/OpencvPicture.hpp"
#include "Unicorn/Xr/Reference/Metric.hpp"
#include "Unicorn/Xr/Widgets/Features/PictureView.hpp"

#include "MiniPathSegment.hpp"

using namespace std;
using namespace std::placeholders;

using namespace boost::qvm;
using namespace boost::units;

using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Aux::Geolocation;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::detail;
using namespace Unicorn::Xr::detail::Parts;
using namespace Unicorn::Xr::Flow;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Gestures;
using namespace Unicorn::Xr::Graphics;
using namespace Unicorn::Xr::Reference;
using namespace Unicorn::Xr::Sources;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Features;

using namespace Unicorn::Sdk::Simulator::Mockups::Navigator;

Minimap::Minimap(const shared_ptr<Measurer> &measurer, bool centeredOnYou) :
	Widget("Minimap"),
	mMeasurer(measurer),
	mCenteredOnYou(centeredOnYou),
	mMapOrigin(Wgs(40.758077*degree::degrees, -73.979443*degree::degrees)) // Nintendo NY (10 Rockefeller Plaza, New York, NY 10020)
{
	mYou = AddChild(yield_shared(new IsoscelesTriangularPrism(Material::Blue, { 0.5*cm, 1*cm, 0.5*cm })));
	mMap = AddChild(yield_shared(new Map()));

	// 38/cm is a metric approximation of 96/in.
	//auto picture = make_shared<Graphics::detail::FreeImagePicture>("Unicorn-Minimap-Test.png");
	auto picture = make_shared<Graphics::detail::OpencvPicture>("Unicorn-Minimap-Test.png", 38.0/cm);\

	if (X(picture->GetResolution()) == 0)
		throw logic_error("FAIL!");

	mPictureView = mMap->AddChild(yield_shared(new PictureView(picture)));
	mPictureView->SetUpscaleMode(PictureView::ScaleMode::Fill);
	mPictureView->SetSize(8*cm, 8*cm, 1*cm);

	SetSize(8*cm, 8*cm, 1*cm);

	mStatusChangedConnection =
		mMeasurer->AddStatusChangedHandler
		(
			bind(&Minimap::HandleStatusChanged, this, _2)
		);
}

namespace
{
	//constexpr auto scalePerDegree = cm/0.00001;
	//constexpr auto scalePerDegree = cm/0.0001;
	constexpr auto scalePerDegree = 8*cm/0.000075;
}

void Minimap::AddPath(const Location &start, const Location &end)
{
	const auto startLonDegs = start.GetLongitudeInDegrees();
	const auto startLatDegs = start.GetLatitudeInDegrees();

	const auto deltaLonDegs = end.GetLongitudeInDegrees() - startLonDegs;
	const auto deltaLatDegs = end.GetLatitudeInDegrees() - startLatDegs;

	const auto segment = yield_shared(new MiniPathSegment(sqrt(deltaLonDegs*deltaLonDegs + deltaLatDegs*deltaLatDegs) * scalePerDegree));
	mMap->AddChild(segment);
	segment->SetOrientation(rotz_quat(atan2(-deltaLonDegs, deltaLatDegs)));

	const Length x = (startLonDegs + deltaLonDegs/2 - mMapOrigin.GetLongitudeInDegrees()) * scalePerDegree;
	const Length y = (startLatDegs + deltaLatDegs/2 - mMapOrigin.GetLatitudeInDegrees()) * scalePerDegree;
	segment->SetPosition(x, y, 0*m);
}

void Minimap::HandleStatusChanged(const Status &newStatus)
{
	mYou->SetOrientation(rotz_quat(-newStatus.GetOrientation().GetHeadingInRadians()));

	const Length x = (newStatus.GetLocation().GetLongitudeInDegrees() - mMapOrigin.GetLongitudeInDegrees()) * scalePerDegree;
	const Length y = (newStatus.GetLocation().GetLatitudeInDegrees() - mMapOrigin.GetLatitudeInDegrees()) * scalePerDegree;
	const vec<Length, 3> offset = { x, y, 0.0*m };

	if (mCenteredOnYou)
		mMap->SetPosition(-offset);
	else
		mYou->SetPosition(offset);
}
