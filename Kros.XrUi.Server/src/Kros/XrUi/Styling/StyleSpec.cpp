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

#include "StyleSpec.hpp"

#include "Kros/XrUi/Widgets/Widget.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::XrUi;
using namespace Kros::XrUi::Styling;

StyleSpec::StyleSpec() :
	mBlock(nullptr)
{
}

StyleSpec::StyleSpec(StyleTag tag) :
	mTags({ tag })
{
}

StyleSpec::StyleSpec(const StyleBlock &block) :
	mBlock(!block.GetIsDefault() ? value_ptr(block) : nullptr)
{
}

StyleSpec::StyleSpec(initializer_list<StyleTag> tags, const StyleBlock &block) :
	mTags(tags),
	mBlock(!block.GetIsDefault() ? value_ptr(block) : nullptr)
{
}

StyleSpec::StyleSpec(const std::unordered_set<StyleTag> &tags, const StyleBlock &block) :
	mTags(tags),
	mBlock(!block.GetIsDefault() ? value_ptr(block) : nullptr)
{
}

StyleBlock StyleSpec::GetBlock() const
{
	if (mBlock)
		return *mBlock;
	else
		return StyleBlock();
}
