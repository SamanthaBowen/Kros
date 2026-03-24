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

#include "StyleBlock.hpp"

using namespace std;
using namespace Kros::XrUi::Styling;

StyleBlock StyleBlock::GetCascaded(const StyleBlock &upper) const
{
	return
		StyleBlock
		{
			Colors.GetCascaded(upper.Colors),
			Model.GetCascaded(upper.Model),
			Flows.GetCascaded(upper.Flows),
			Layout.GetCascaded(upper.Layout),
			Boxing.GetCascaded(upper.Boxing),
			Texts.GetCascaded(upper.Texts),
			Buttons.GetCascaded(upper.Buttons)
		};
}

void StyleBlock::Cascade(const StyleBlock &upper)
{
	Colors.Cascade(upper.Colors);
	Model.Cascade(upper.Model);
	Flows.Cascade(upper.Flows);
	Layout.Cascade(upper.Layout);
	Boxing.Cascade(upper.Boxing);
	Texts.Cascade(upper.Texts);
	Buttons.Cascade(upper.Buttons);
}

Style StyleBlock::Compute(const Style &parent) const &
{
	return Compute(optional<reference_wrapper<const Style>>(parent));
}

Style StyleBlock::Compute(optional<reference_wrapper<const Style>> parent) const &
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

Style StyleBlock::Compute(const Style &parent) &&
{
	return move(*this).Compute(optional<reference_wrapper<const Style>>(parent));
}

Style StyleBlock::Compute(optional<reference_wrapper<const Style>> parent) &&
{
	const auto colorStyle = move(Colors).Compute(parent ? parent->get().Colors : optional<const ColorStyle>(nullopt));
	const auto modelStyle = move(Model).Compute(colorStyle, parent ? parent->get().Model : optional<const ModelStyle>(nullopt));
	const auto flowStyle = move(Flows).Compute(parent ? parent->get().Flows : optional<const FlowStyle>(nullopt));
	const auto flow = move(flowStyle).GetPreferredFlow();
	
	return
		Style
		{
			colorStyle,
			modelStyle,
			flowStyle,
			move(Layout).Compute(parent ? parent->get().Layout : optional<const LayoutStyle>(nullopt), flow),
			move(Boxing).Compute(colorStyle, modelStyle, flow, parent ? parent->get().Boxing : optional<const BoxingStyle>(nullopt)),
			move(Texts).Compute(parent ? parent->get().Texts : optional<const TextStyle>(nullopt)),
			move(Buttons).Compute(colorStyle, parent ? parent->get().Buttons : optional<const ButtonStyle>(nullopt))
		};
}
