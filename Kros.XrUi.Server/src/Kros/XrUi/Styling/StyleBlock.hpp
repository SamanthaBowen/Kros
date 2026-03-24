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

#ifndef Kros_XrUi_Styling_StyleBlock_hpp
#define Kros_XrUi_Styling_StyleBlock_hpp

#include <Kros/Utils/arbitrary_args.hpp>

#include "Style.hpp"
#include "Groups/BoxingStyleSpec.hpp"
#include "Groups/ButtonStyleSpec.hpp"
#include "Groups/ColorStyleSpec.hpp"
#include "Groups/FlowStyleSpec.hpp"
#include "Groups/LayoutStyleSpec.hpp"

namespace Kros::XrUi::Styling
{
	//! \brief A set of property specifications that affect the appearance of StylableEntities.
	struct StyleBlock
	{
		ColorStyleSpec Colors;
		ModelStyleSpec Model;
		FlowStyleSpec Flows;
		LayoutStyleSpec Layout;
		BoxingStyleSpec Boxing; // TODO: Merge Boxing into Layout?
		TextStyleSpec Texts;
		ButtonStyleSpec Buttons;

		StyleBlock() = default;
		StyleBlock(const StyleBlock &other) = default;
		StyleBlock(StyleBlock &&other) = default;
		StyleBlock(StyleBlock &other) = default;

		StyleBlock
		(
			const ColorStyleSpec &colors,
			const ModelStyleSpec &model,
			const FlowStyleSpec &flows,
			const LayoutStyleSpec &layout,
			const BoxingStyleSpec &boxing,
			const TextStyleSpec &texts,
			const ButtonStyleSpec &buttons
		);

		template <typename... Args>
		StyleBlock(Args &&... args);

		explicit operator Style() const;

		StyleBlock &operator =(const StyleBlock &rhs) = default;
		StyleBlock &operator =(StyleBlock &&rhs) = default;

		/* TODO: 
		bool operator ==(const StyleBlock &rhs) const;
		bool operator !=(const StyleBlock &rhs) const;
		*/

		bool GetIsDefault() const;
		bool GetIsFullySpecified() const;
		StyleBlock GetCascaded(const StyleBlock &upper) const;
		void Cascade(const StyleBlock &upper);
		
		Style Compute(const Style &parent) const &;
		Style Compute(std::optional<std::reference_wrapper<const Style>> parent) const &;
		Style Compute(const Style &parent) &&;
		Style Compute(std::optional<std::reference_wrapper<const Style>> parent) &&;
	};

	inline StyleBlock::StyleBlock
	(
		const ColorStyleSpec &colors,
		const ModelStyleSpec &model,
		const FlowStyleSpec &flows,
		const LayoutStyleSpec &layout,
		const BoxingStyleSpec &boxing,
		const TextStyleSpec &texts,
		const ButtonStyleSpec &buttons
	) :
		Colors(colors),
		Model(model),
		Flows(flows),
		Layout(layout),
		Boxing(boxing),
		Texts(texts),
		Buttons(buttons)
	{
	}

	template <typename... Args>
	inline StyleBlock::StyleBlock(Args &&... args)
	{
		Utils::arbitrary_params
		(
			Colors,
			Model,
			Flows,
			Layout,
			Boxing,
			Texts,
			Buttons
		) =
			Utils::arbitrary_args(std::forward<Args>(args)...);
	}

	inline StyleBlock::operator Style() const
	{
		return Compute(std::nullopt);
	}

	inline bool StyleBlock::GetIsDefault() const
	{
		return
			Colors.GetIsDefault() and
			Model.GetIsDefault() and
			Flows.GetIsDefault() and
			Layout.GetIsDefault() and
			Boxing.GetIsDefault() and
			Texts.GetIsDefault() and
			Buttons.GetIsDefault();
	}

	inline bool StyleBlock::GetIsFullySpecified() const
	{
		return
			Colors.GetIsFullySpecified() and
			Model.GetIsFullySpecified(Colors) and
			Flows.GetIsFullySpecified() and
			Layout.GetIsFullySpecified(Flows) and
			Boxing.GetIsFullySpecified(Colors, Model, Flows) and
			Texts.GetIsFullySpecified() and
			Buttons.GetIsFullySpecified(Colors, Model);
	}

	/* TODO: 
	inline bool StyleBlock::operator ==(const StyleBlock &rhs) const
	{
		return
			(Colors == rhs.Colors) and
			(Model == rhs.Model) and
			(Flows == rhs.Flows) and
			(Layout == rhs.Layout) and
			(Boxing == rhs.Boxing) and
			(Texts == rhs.Texts) and
			(Buttons == rhs.Buttons);
	}

	inline bool StyleBlock::operator !=(const StyleBlock &rhs) const
	{
		return !(*this == rhs);
	}
	*/
}

#endif
