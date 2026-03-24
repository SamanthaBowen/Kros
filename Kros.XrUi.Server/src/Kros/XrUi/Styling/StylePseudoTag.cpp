/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#include "StylePseudoTag.hpp"

#include <boost/dynamic_bitset.hpp>

#include "Kros/XrUi/Widgets/Widget.hpp"

using namespace std;
using namespace boost;
using namespace Kros::Utils;
using namespace Kros::XrUi::Styling;
using namespace Kros::XrUi::Styling::detail;
using namespace Kros::XrUi::Widgets;

StylePseudoTagSwitchBase::StylePseudoTagSwitchBase(UiElement *uiElement) :
	mUiElement(uiElement)
{
}

unsigned long StylePseudoTagSwitchBase::GetHasStylePseudoTags(array_view<StylePseudoTag> tags) const
{
	dynamic_bitset<unsigned long> flags(tags.size());
	
	for (size_t i = 0; i < tags.size(); ++i)
		flags.set(i, mUiElement->GetHasStylePseudoTag(tags[i]));
	
	return flags.to_ulong();
}

void StylePseudoTagSwitchBase::SetHasStylePseudoTags(array_view<StylePseudoTag> tags, unsigned long flags)
{
	mUiElement->SetHasStylePseudoTags(tags, flags);
}

void StylePseudoTagSwitchBase::ReleaseStylePseudoTagSwitches(array_view<StylePseudoTag> tags)
{
	for (const auto &tag : tags)
		mUiElement->ReleaseStylePseudoTagSwitch(tag);
}

StylePseudoTagSwitch<1>::StylePseudoTagSwitch(UiElement *uiElement, StylePseudoTag tag) :
	StylePseudoTagSwitchBase(uiElement),
	mTag(tag)
{
}

StylePseudoTagSwitch<1>::~StylePseudoTagSwitch()
{
	ReleaseStylePseudoTagSwitches(array_view<const StylePseudoTag>(&mTag, 1));
}

bool StylePseudoTagSwitch<1>::Get() const
{
	return mUiElement->GetHasStylePseudoTag(mTag);
}

void StylePseudoTagSwitch<1>::Set(bool on)
{
	SetHasStylePseudoTags(array_view<const StylePseudoTag>(&mTag, 1), on ? 0b1 : 0b0);
}
