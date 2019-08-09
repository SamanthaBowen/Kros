#include "KeyButton.hpp"

#include "Unicorn/Xr/Reference/Metric.hpp"

using namespace std;
using namespace boost::qvm;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Flow;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Input::detail;
using namespace Unicorn::Xr::Reference;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Features;

KeyButton::KeyButton
(
	optional<utf8> lv0,
	optional<utf8> lv1,
	optional<utf8> lv2,
	optional<utf8> lv3,
	double heightRatio,
	double widthRatio
) :
	mFace(unique_ptr<KeyFace>(new KeyFace())),
	mInner(AddChildUnowned(make_unique<HoldButton>()))
{
	mFace->SetLabelValues(lv0, lv1, lv2, lv3);

	SetSize(2*cm * heightRatio, 2*cm * widthRatio, 0*cm);

	mInner->SetIsAutoSized(false);
	mInner->SetFaceWidget(mFace.get());
	mInner->SetMaxTravel(4*mm);
	mInner->AddSizeSpecsChangedHandler
	(
		[this](auto &&o, auto &&n)
		{
			SetMinimumSize(n.Minimum);
			SetMaximumSize(n.Maximum);
		}
	);
}

void KeyButton::HandleSizeChanged(const Size &oldSize, const Size &newSize)
{
	mInner->SetSize(newSize);
}
