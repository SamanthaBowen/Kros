#include "StylePseudoTag.hpp"

#include <boost/dynamic_bitset.hpp>

#include "Kros/XrUi/Widgets/Widget.hpp"

using namespace std;
using namespace boost;
using namespace Kros::Utils;
using namespace Kros::XrUi::Styling;
using namespace Kros::XrUi::Styling::detail;
using namespace Kros::XrUi::Widgets;

StylePseudoTagSwitchBase::StylePseudoTagSwitchBase(Widget *widget) :
	mWidget(widget)
{
}

unsigned long StylePseudoTagSwitchBase::GetHasStylePseudoTags(array_view<StylePseudoTag> tags) const
{
	dynamic_bitset<unsigned long> flags(tags.size());
	
	for (size_t i = 0; i < tags.size(); ++i)
		flags.set(i, mWidget->GetHasStylePseudoTag(tags[i]));
	
	return flags.to_ulong();
}

void StylePseudoTagSwitchBase::SetHasStylePseudoTags(array_view<StylePseudoTag> tags, unsigned long flags)
{
	mWidget->SetHasStylePseudoTags(tags, flags);
}

void StylePseudoTagSwitchBase::ReleaseStylePseudoTagSwitches(array_view<StylePseudoTag> tags)
{
	for (const auto &tag : tags)
		mWidget->ReleaseStylePseudoTagSwitch(tag);
}

StylePseudoTagSwitch<1>::StylePseudoTagSwitch(Widget *widget, StylePseudoTag tag) :
	StylePseudoTagSwitchBase(widget),
	mTag(tag)
{
}

StylePseudoTagSwitch<1>::~StylePseudoTagSwitch()
{
	ReleaseStylePseudoTagSwitches(array_view<const StylePseudoTag>(&mTag, 1));
}

bool StylePseudoTagSwitch<1>::Get() const
{
	return mWidget->GetHasStylePseudoTag(mTag);
}

void StylePseudoTagSwitch<1>::Set(bool on)
{
	SetHasStylePseudoTags(array_view<const StylePseudoTag>(&mTag, 1), on ? 0b1 : 0b0);
}
