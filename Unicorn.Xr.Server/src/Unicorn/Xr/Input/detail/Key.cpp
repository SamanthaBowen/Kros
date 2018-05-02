#include "Key.hpp"

using namespace std;
using namespace boost::qvm;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Flow;
using namespace Unicorn::Xr::Input::detail;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Features;

Key::Key
(
	optional<utf8> lv0,
	optional<utf8> lv1,
	optional<utf8> lv2,
	optional<utf8> lv3,
	double heightRatio,
	double widthRatio
) :
	mFace(yield_shared(new KeyFace())),
	mInner(AddChild(yield_shared(new HoldButton())))
{
	mFace->SetLabelValues(lv0, lv1, lv2, lv3);

	SetSize(0.02 * heightRatio, 0.02 * widthRatio, 0);

	mInner->SetIsAutoSized(false);
	mInner->SetFaceWidget(mFace);
	mInner->AddSizeSpecsChangedHandler
	(
		[this](auto &&o, auto &&n)
		{
			SetMinimumSize(n.Minimum);
			SetMaximumSize(n.Maximum);
		}
	);
}

void Key::HandleSizeChanged(const vec<double, 3> &oldSize, const vec<double, 3> &newSize)
{
	mInner->SetSize(newSize);
}
