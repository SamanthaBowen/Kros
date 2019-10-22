#include "StyleSpec.hpp"

#include "Unicorn/Xr/Widgets/Widget.hpp"

using namespace std;
using namespace Unicorn::Utils;
using namespace Unicorn::Xr::Styling;
using namespace Unicorn::Xr::Widgets;

StyleSpec::StyleSpec() :
	mBlock(nullptr)
{
}

StyleSpec::StyleSpec(const StyleBlock &block) :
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

optional<Style> StyleSpec::TryCompute(const Widget *widget) const
{
	auto block = GetBlock();
	
	// Cascade Stylesheets
	for (const Entity *stylesheetProvider = widget; stylesheetProvider != nullptr; stylesheetProvider = stylesheetProvider->GetParent())
	{
		if (const auto &stylesheet = stylesheetProvider->GetSpecifiedStylesheet())
			block = block.Cascade(stylesheet->GetCascadedBlock(widget));
	}
	
	// Parent Style for Inheritance
	optional<Style> parentStyle;
	if (widget)
	{
		if (const auto parent = widget->GetParent())
			parentStyle = parent->GetEffectiveStyle();
	}
	
	if (!block.GetIsFullySpecified() and !parentStyle.has_value())
		return nullopt;
	
	return block.Compute(parentStyle ? *parentStyle : optional<reference_wrapper<const Style>>(nullopt));
}
