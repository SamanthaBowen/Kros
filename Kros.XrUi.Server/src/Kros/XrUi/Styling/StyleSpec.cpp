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

optional<Style> StyleSpec::TryCompute(const StylableEntity *entity) const
{
	auto block = GetBlock();

	// Cascade Stylesheets
	for (const Entity *stylesheetProvider = entity; stylesheetProvider != nullptr; stylesheetProvider = stylesheetProvider->GetParent())
	{
		if (const auto &stylesheet = stylesheetProvider->GetSpecifiedStylesheet())
			block = block.Cascade(stylesheet->GetCascadedBlock(entity));
	}

	// Parent Style for Inheritance
	optional<Style> parentStyle;
	if (entity)
	{
		if (const auto parent = entity->GetParent())
			parentStyle = parent->GetEffectiveStyle();
	}

	if (!parentStyle.has_value() and !block.GetIsFullySpecified())
		return nullopt;

	return block.Compute(parentStyle ? *parentStyle : optional<reference_wrapper<const Style>>(nullopt));
}
