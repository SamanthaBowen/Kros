#include "TextSelectionSpan.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Parts;
using namespace Unicorn::Xr::Widgets;

TextSelectionSpan::TextSelectionSpan() :
	mPlaneX0(AddChild(yield_shared(new Plane(false)))),
	mPlaneX1(AddChild(yield_shared(new Plane(false)))),
	mPlaneY0(AddChild(yield_shared(new Plane(false)))),
	mPlaneY1(AddChild(yield_shared(new Plane(false)))),
	mPlaneZ0(AddChild(yield_shared(new Plane(false)))),
	mPlaneZ1(AddChild(yield_shared(new Plane(false))))
{
	double tauDiv4 = acos(0.0);

	mPlaneX0->SetOrientation(roty_quat(tauDiv4));
	mPlaneX1->SetOrientation(roty_quat(-tauDiv4));
	mPlaneY0->SetOrientation(rotx_quat(-tauDiv4));
	mPlaneY1->SetOrientation(rotx_quat(tauDiv4));

	mPlaneZ1->SetOrientation(roty_quat(2*tauDiv4));

	SetSize(0.1, 0.1, 0.1);
}

void TextSelectionSpan::HandleSizeChanged(const vec<double, 3> &oldSize, const vec<double, 3> &newSize)
{
	const auto sizeHalf = newSize / 2;

	mPlaneX0->SetPosition(-X(sizeHalf), 0, 0);
	mPlaneX1->SetPosition(X(sizeHalf), 0, 0);
	mPlaneY0->SetPosition(0, -Y(sizeHalf), 0);
	mPlaneY1->SetPosition(0, Y(sizeHalf), 0);
	mPlaneZ0->SetPosition(0, 0, -Z(sizeHalf));
	mPlaneZ1->SetPosition(0, 0, -Z(sizeHalf));

	mPlaneX0->SetSize(ZY0(newSize));
	mPlaneX1->SetSize(ZY0(newSize));
	mPlaneY0->SetSize(XZ0(newSize));
	mPlaneY1->SetSize(XZ0(newSize));
	mPlaneZ0->SetSize(XY0(newSize));
	mPlaneZ1->SetSize(XY0(newSize));
}
