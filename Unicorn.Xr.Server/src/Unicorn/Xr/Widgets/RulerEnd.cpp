#include "RulerEnd.hpp"

#include "Unicorn/Xr/detail/Parts/Cube.hpp"
#include "Unicorn/Xr/Reference/Metric.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Unicorn::Xr::detail;
using namespace Unicorn::Xr::detail::Parts;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Reference;
using namespace Unicorn::Xr::Widgets;

RulerEnd::RulerEnd() :
	Widget("Ruler End"),
	mCube(AddChildUnowned(make_unique<Cube>(Material::Regular))),
	mOpposite()
{
	SetSize(0.01*m, 0.01*m, 0.01*m);
}

shared_ptr<RulerEnd> RulerEnd::GetOpposite()
{
	return mOpposite.lock();
}

void RulerEnd::HandleSizeChanged(const Size &oldSize, const Size &newSize)
{
	mCube->SetSize(newSize);
}

void RulerEnd::HandleThemeChanged()
{
	// TODO: Side based on Theme
}
