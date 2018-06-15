#include "RulerEnd.hpp"

#include "Unicorn/Xr/detail/Parts/Cube.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Unicorn::Xr::detail;
using namespace Unicorn::Xr::detail::Parts;
using namespace Unicorn::Xr::Widgets;

RulerEnd::RulerEnd() :
	Widget("Ruler End"),
	mCube(AddChild(yield_shared(new Cube(Material::Regular)))),
	mOpposite()
{
	SetSize(0.01, 0.01, 0.01);
}

shared_ptr<RulerEnd> RulerEnd::GetOpposite()
{
	return mOpposite.lock();
}

void RulerEnd::HandleSizeChanged(const vec<double, 3> &oldSize, const vec<double, 3> &newSize)
{
	mCube->SetSize(newSize);
}

void RulerEnd::HandleThemeChanged()
{
	// TODO: Side based on Theme
}
