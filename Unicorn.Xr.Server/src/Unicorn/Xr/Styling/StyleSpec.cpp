#include "StyleSpec.hpp"

using namespace std;
using namespace Unicorn::Xr::Styling;
using namespace Unicorn::Xr::Widgets;

Style StyleSpec::Compute(const Widget *widget)
{
	const auto &block = *mBlock;
	
	optional<reference_wrapper<const Style>> cascadedStyle;
	optional<reference_wrapper<const Style>> parentStyle;
	
	if (widget)
	{
		cascadedStyle = widget->GetCascadedStyle();
		
		if (const auto parent = widget->GetParent())
			parentStyle = parent->GetEffectiveStyle();
	}
	
	const auto flowStyle = block.Flows.Compute(cascadedStyle ? cascadedStyle.Flows : nullopt, parentStyle ? parentStyle.Flows : nullopt);
	
	return
		Style
		{
			flowStyle,
			block.Boxing.Calculate(flowStyle.GetPreferredFlow(), cascadedStyle ? cascadedStyle.Boxing : nullopt, parentStyle ? parentStyle.Flows : nullopt)
		};
}
