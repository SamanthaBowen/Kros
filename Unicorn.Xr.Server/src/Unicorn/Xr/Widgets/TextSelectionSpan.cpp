#include "TextSelectionSpan.hpp"

#include "Unicorn/Xr/Reference/Metric.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::detail;
using namespace Unicorn::Xr::detail::Parts;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Reference;
using namespace Unicorn::Xr::Widgets;

TextSelectionSpan::TextSelectionSpan() :
	mPlaneX0(AddChildUnowned(make_unique<Plane>(Material::AccentTranslucent, false))),
	mPlaneX1(AddChildUnowned(make_unique<Plane>(Material::AccentTranslucent, false))),
	mPlaneY0(AddChildUnowned(make_unique<Plane>(Material::AccentTranslucent, false))),
	mPlaneY1(AddChildUnowned(make_unique<Plane>(Material::AccentTranslucent, false))),
	mPlaneZ0(AddChildUnowned(make_unique<Plane>(Material::AccentTranslucent, false))),
	mPlaneZ1(AddChildUnowned(make_unique<Plane>(Material::AccentTranslucent, false)))
{
	double tauDiv4 = acos(0.0);

	mPlaneX0->SetOrientation(roty_quat(tauDiv4));
	mPlaneX1->SetOrientation(roty_quat(-tauDiv4));
	mPlaneY0->SetOrientation(rotx_quat(-tauDiv4));
	mPlaneY1->SetOrientation(rotx_quat(tauDiv4));

	mPlaneZ1->SetOrientation(roty_quat(2*tauDiv4));

	SetSize(0.1*m, 0.1*m, 0.1*m);
}

void TextSelectionSpan::HandleSizeChanged(const Size &oldSize, const Size &newSize)
{
	constexpr auto zeroLength = Length::from_value(0);

	const auto sizeHalf = newSize / 2;

	mPlaneX0->SetPosition(-X(sizeHalf), zeroLength, zeroLength);
	mPlaneX1->SetPosition(X(sizeHalf), zeroLength, zeroLength);
	mPlaneY0->SetPosition(zeroLength, -Y(sizeHalf), zeroLength);
	mPlaneY1->SetPosition(zeroLength, Y(sizeHalf), zeroLength);
	mPlaneZ0->SetPosition(zeroLength, zeroLength, -Z(sizeHalf));
	mPlaneZ1->SetPosition(zeroLength, zeroLength, -Z(sizeHalf));

	mPlaneX0->SetSize(ZY(newSize));
	mPlaneX1->SetSize(ZY(newSize));
	mPlaneY0->SetSize(XZ(newSize));
	mPlaneY1->SetSize(XZ(newSize));
	mPlaneZ0->SetSize(XY(newSize));
	mPlaneZ1->SetSize(XY(newSize));
}
