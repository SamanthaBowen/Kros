#include "TurnArrow.hpp"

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

TurnArrow::TurnArrow() :
	MovableEntity("Turn Arrow"),
	mHead(AddChildUnowned(make_unique<IsoscelesTriangularPrism>(vec<Length, 3>{ 25*cm, 25*cm, 5*cm }))),
	mTail(AddChildUnowned(make_unique<Cube>(vec<Length, 3>{ 5*cm, 25*cm, 5*cm })))
{
	mHead->SetPosition(0*cm, 12.5*cm, 0*cm);
	mTail->SetPosition(0*cm, -12.5*cm, 0*cm);
}

void TurnArrow::HandleThemeChanged()
{
	const auto theme = GetTheme();
	
	mHead->SetMaterial(theme->GetMaterial(Material::Green));
	mTail->SetMaterial(theme->GetMaterial(Material::Green));
}
