#include "StylePsuedoTag.hpp"

#include "Unicorn/Xr/Widgets/Widget.hpp"

using namespace std;
using namespace Unicorn::Xr::Styling;
using namespace Unicorn::Xr::Widgets;

StylePsuedoTagSwitch::StylePsuedoTagSwitch(Widget *widget, StylePsuedoTag tag) :
	mWidget(widget),
	mTag(tag)
{
}

StylePsuedoTagSwitch::~StylePsuedoTagSwitch()
{
	mWidget->ReleaseStylePsuedoTagSwitch(mTag);
}

bool StylePsuedoTagSwitch::Get() const
{
	return mWidget->GetStylePsuedoTagSet(mTag);
}

void StylePsuedoTagSwitch::Set(bool on)
{
	mWidget->SetStylePsuedoTagSet(mTag, on);
}
