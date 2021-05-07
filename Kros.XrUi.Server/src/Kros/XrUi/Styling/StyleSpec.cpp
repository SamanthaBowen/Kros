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
