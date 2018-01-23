#include "RulerEnd.hpp"

#include "Unicorn/Xr/detail/Basics/Cube.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Unicorn::Xr::detail::Basics;
using namespace Unicorn::Xr::Widgets;

RulerEnd::RulerEnd() :
	Widget("Ruler End"),
	mCube(AddChild(yield_shared(new Cube()))),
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
	mCube->SetMaterial(GetTheme()->GetRegularMaterial());
}
