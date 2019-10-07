#include "MiniPathSegment.hpp"

#include "Unicorn/Xr/Reference/Metric.hpp"

using namespace std;

using namespace boost::qvm;
using namespace boost::units;

using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::detail;
using namespace Unicorn::Xr::detail::Parts;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Gestures;
using namespace Unicorn::Xr::Reference;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Features;

using namespace Unicorn::Sdk::Simulator::Mockups::Navigator;

MiniPathSegment::MiniPathSegment(Length length) :
	MovableEntity("Mini Path Segment"),
	mLine(AddChildUnowned(make_unique<Cube>(vec<Length, 3>{ 0.25*cm, length, 0.25*cm }))),
	mArrow(AddChildUnowned(make_unique<IsoscelesTriangularPrism>(vec<Length, 3>{ 0.5*cm, 1*cm, 0.25*cm })))
{
	//mArrow->SetOrientation(rotx_quat(-tauDiv4));
}

void MiniPathSegment::HandleThemeChanged()
{
	const auto theme = GetTheme();
	
	mLine->SetMaterial(theme->GetMaterial(Material::Green));
	mArrow->SetMaterial(theme->GetMaterial(Material::Green));
}
