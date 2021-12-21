#include "RulerEnd.hpp"

#include "Kros/XrUi/Reference/MeasurementUnits.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Kros::XrUi::detail;
using namespace Kros::XrUi::detail::Parts;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Reference;
using namespace Kros::XrUi::Widgets;
using namespace Kros::XrUi::Styling;

RulerEnd::RulerEnd() :
	Widget("Ruler End"),
	mCube(AddChildUnowned(make_unique<Cube>())),
	mOpposite()
{
	SetSpecifiedSize(0.01*m, 0.01*m, 0.01*m);
}

RulerEnd *RulerEnd::GetOpposite()
{
	return mOpposite;
}

void RulerEnd::HandleSizeChanged(const Size &oldSize, const Size &newSize)
{
	mCube->SetSize(newSize);
}

void RulerEnd::HandleEffectiveStyleChanged(const Style &oldStyle, const Style &newStyle)
{
	// TODO: Side based on Theme
	
	mCube->SetMaterial(newStyle.Model.AccentMaterial);
}
