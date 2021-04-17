#include "StyleBlock.hpp"

using namespace std;
using namespace Kros::XrUi::Styling;

Style StyleBlock::Compute(optional<reference_wrapper<const Style>> parent) const
{
	const auto colorStyle = Colors.Compute(parent ? parent->get().Colors : optional<const ColorStyle>(nullopt));
	const auto modelStyle = Model.Compute(colorStyle, parent ? parent->get().Model : optional<const ModelStyle>(nullopt));
	const auto flowStyle = Flows.Compute(parent ? parent->get().Flows : optional<const FlowStyle>(nullopt));
	const auto flow = flowStyle.GetPreferredFlow();
	
	return
		Style
		{
			colorStyle,
			modelStyle,
			flowStyle,
			Layout.Compute(parent ? parent->get().Layout : optional<const LayoutStyle>(nullopt), flow),
			Boxing.Compute(colorStyle, modelStyle, flow, parent ? parent->get().Boxing : optional<const BoxingStyle>(nullopt)),
			Texts.Compute(parent ? parent->get().Texts : optional<const TextStyle>(nullopt)),
			Buttons.Compute(colorStyle, parent ? parent->get().Buttons : optional<const ButtonStyle>(nullopt))
		};
}
