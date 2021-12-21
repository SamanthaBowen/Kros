#include "TurnArrow.hpp"

#include <Kros/XrUi/Reference/MeasurementUnits.hpp>
#include <Kros/XrUi/Scenes/Materials/SolidColorMaterial.hpp>

using namespace std;

using namespace boost::qvm;
using namespace boost::units;

using namespace Kros::Utils;
using namespace Kros::Utils::Text;

using namespace Kros::XrUi;
using namespace Kros::XrUi::detail;
using namespace Kros::XrUi::detail::Parts;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Gestures;
using namespace Kros::XrUi::Reference;
using namespace Kros::XrUi::Widgets;
using namespace Kros::XrUi::Widgets::Features;
using namespace Kros::XrUi::Scenes;

using namespace Kros::Sdk::Simulator::Mockups::Navigator;

TurnArrow::TurnArrow() :
	MovableEntity("Turn Arrow"),
	mHead(AddChildUnowned(make_unique<IsoscelesTriangularPrism>(vec<Length, 3>{ 25*cm, 25*cm, 5*cm }))),
	mTail(AddChildUnowned(make_unique<Cube>(vec<Length, 3>{ 5*cm, 25*cm, 5*cm })))
{
	mHead->SetPosition(0*cm, 12.5*cm, 0*cm);
	mTail->SetPosition(0*cm, -12.5*cm, 0*cm);
	
	mHead->SetMaterial(SolidColorMaterial(0.0, 1.0, 0.0));
	mTail->SetMaterial(SolidColorMaterial(0.0, 1.0, 0.0));
}
