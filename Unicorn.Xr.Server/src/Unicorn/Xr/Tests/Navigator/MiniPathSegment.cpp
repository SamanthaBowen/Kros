#include "MiniPathSegment.hpp"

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

MiniPathSegment::MiniPathSegment(Length length) :
	MovableEntity("Mini Path Segment")
{
	mLine = AddChild(yield_shared(new Cube(Material::Green, { 0.25*cm, length, 0.25*cm })));
	mArrow = AddChild(yield_shared(new IsoscelesTriangularPrism(Material::Green, { 0.5*cm, 1*cm, 0.25*cm })));
	//mArrow->SetOrientation(rotx_quat(-tauDiv4));
}
