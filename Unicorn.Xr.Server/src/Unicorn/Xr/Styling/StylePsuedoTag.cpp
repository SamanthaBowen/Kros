#include "StylePsuedoTag.hpp"

#include <boost/dynamic_bitset.hpp>

#include "Unicorn/Xr/Widgets/Widget.hpp"

using namespace std;
using namespace boost;
using namespace Unicorn::Utils;
using namespace Unicorn::Xr::Styling;
using namespace Unicorn::Xr::Styling::detail;
using namespace Unicorn::Xr::Widgets;

StylePsuedoTagSwitchBase::StylePsuedoTagSwitchBase(Widget *widget) :
	mWidget(widget)
{
}

unsigned long StylePsuedoTagSwitchBase::GetHasStylePsuedoTags(array_view<StylePsuedoTag> tags) const
{
	dynamic_bitset<unsigned long> flags(tags.size());
	
	for (size_t i = 0; i < tags.size(); ++i)
		flags.set(i, mWidget->GetHasStylePsuedoTag(tags[i]));
	
	return flags.to_ulong();
}

void StylePsuedoTagSwitchBase::SetHasStylePsuedoTags(array_view<StylePsuedoTag> tags, unsigned long flags)
{
	mWidget->SetHasStylePsuedoTags(tags, flags);
}

void StylePsuedoTagSwitchBase::ReleaseStylePsuedoTagSwitches(array_view<StylePsuedoTag> tags)
{
	for (const auto &tag : tags)
		mWidget->ReleaseStylePsuedoTagSwitch(tag);
}

StylePsuedoTagSwitch<1>::StylePsuedoTagSwitch(Widget *widget, StylePsuedoTag tag) :
	StylePsuedoTagSwitchBase(widget),
	mTag(tag)
{
}

StylePsuedoTagSwitch<1>::~StylePsuedoTagSwitch()
{
	ReleaseStylePsuedoTagSwitches(array_view<const StylePsuedoTag>(&mTag, 1));
}

bool StylePsuedoTagSwitch<1>::Get() const
{
	return mWidget->GetHasStylePsuedoTag(mTag);
}

void StylePsuedoTagSwitch<1>::Set(bool on)
{
	SetHasStylePsuedoTags(array_view<const StylePsuedoTag>(&mTag, 1), on ? 0b1 : 0b0);
}
