#include "PathSegment.hpp"

#include "Unicorn/Xr/detail/Parts/Cube.hpp"
#include "Unicorn/Xr/detail/Parts/IsoscelesTriangularPrism.hpp"
#include "Unicorn/Xr/Reference/Metric.hpp"

using namespace std;

using namespace boost::qvm;
using namespace boost::units;

using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::detail;
using namespace Unicorn::Xr::detail::Parts;
using namespace Unicorn::Xr::Flow;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Gestures;
using namespace Unicorn::Xr::Reference;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Features;
using namespace Unicorn::Xr::Tests;
using namespace Unicorn::Xr::Tests::Navigator;

PathSegment::PathSegment(Length length) :
	MovableEntity("Path Segment")
{
	// TODO: Some places in code use M_PI, which is not standard. Have Unicorn::Utils::Math::pi and ...::tau;
	const auto tauDiv4 = acos(0.0);

	mLine = AddChild(yield_shared(new Cube(Material::Green, { 4*cm, 4*cm, length })));
	mArrow = AddChild(yield_shared(new IsoscelesTriangularPrism(Material::Green, { 25*cm, 50*cm, 4*cm })));
	mArrow->SetOrientation(rotx_quat(-tauDiv4));
}
