#include "Style.hpp"

using namespace std;
using namespace Unicorn::Xr::Styling;

Style StyleBlock::Compute(optional<reference_wrapper<const Style>> parent) const
{
	const auto colorStyle = Colors.Compute(parent ? parent->get().Colors : optional<const ColorStyle>(nullopt));
	const auto flowStyle = Flows.Compute(parent ? parent->get().Flows : optional<const FlowStyle>(nullopt));
	
	return
		Style
		{
			colorStyle,
			flowStyle,
			Boxing.Compute(colorStyle, flowStyle.GetPreferredFlow(), parent ? parent->get().Boxing : optional<const BoxingStyle>(nullopt))
		};
}
