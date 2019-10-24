#include "PathSegment.hpp"

#include <Unicorn/Utils/Math/Constants.hpp>
#include <Unicorn/Xr/Reference/Metric.hpp>
#include <Unicorn/Xr/Styling/SolidColorMaterial.hpp>

using namespace std;

using namespace boost::qvm;
using namespace boost::units;

using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Math;
using namespace Unicorn::Utils::Text;
using namespace Unicorn::Aux::Graphics::Colors;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::detail;
using namespace Unicorn::Xr::detail::Parts;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Gestures;
using namespace Unicorn::Xr::Reference;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Features;
using namespace Unicorn::Xr::Styling;

using namespace Unicorn::Sdk::Simulator::Mockups::Navigator;

PathSegment::PathSegment(Length length) :
	MovableEntity("Path Segment"),
	mLine(AddChildUnowned(make_unique<Cube>(vec<Length, 3>{ 4*cm, 4*cm, length }))),
	mArrow(AddChildUnowned(make_unique<IsoscelesTriangularPrism>(vec<Length, 3>{ 25*cm, 50*cm, 4*cm })))
{
	mArrow->SetOrientation(rotx_quat(-quarter_tau));
	
	mLine->SetMaterial(SolidColorMaterial(0.0, 1.0, 0.0));
	mArrow->SetMaterial(SolidColorMaterial(0.0, 1.0, 0.0));
}
