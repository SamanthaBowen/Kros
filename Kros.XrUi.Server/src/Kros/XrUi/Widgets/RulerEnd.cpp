#include "RulerEnd.hpp"

#include "Unicorn/Xr/Reference/Metric.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Unicorn::Xr::detail;
using namespace Unicorn::Xr::detail::Parts;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Reference;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Styling;

RulerEnd::RulerEnd() :
	Widget("Ruler End"),
	mCube(AddChildUnowned(make_unique<Cube>())),
	mOpposite()
{
	SetSize(0.01*m, 0.01*m, 0.01*m);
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
