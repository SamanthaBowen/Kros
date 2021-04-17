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

		StyleBlock();
		StyleBlock(const ColorStyleSpec &colors);
		StyleBlock(const ModelStyleSpec &model);
		StyleBlock(const LayoutStyleSpec &layout);
		StyleBlock(const BoxingStyleSpec &boxing);
		StyleBlock(const TextStyleSpec &texts);
		StyleBlock(const ButtonStyleSpec &buttons);

		// TODO: Use a single template constructor to avoid having so many of these constructors.

		StyleBlock
		(
			const ColorStyleSpec &colors,
			const ModelStyleSpec &model
		);

		StyleBlock
		(
			const ColorStyleSpec &colors,
			const BoxingStyleSpec &boxing
		);

		StyleBlock
		(
			const ColorStyleSpec &colors,
			const TextStyleSpec &texts
		);

		StyleBlock
		(
			const LayoutStyleSpec &layout,
			const BoxingStyleSpec &boxing
		);

		StyleBlock
		(
			const LayoutStyleSpec &layout,
			const TextStyleSpec &boxing
		);

		StyleBlock
		(
			const BoxingStyleSpec &boxing,
			const TextStyleSpec &texts
		);

		StyleBlock
		(
			const ColorStyleSpec &colors,
			const ModelStyleSpec &model,
			const ButtonStyleSpec &buttons
		);

		StyleBlock
		(
			const ColorStyleSpec &colors,
			const ModelStyleSpec &model,
			const TextStyleSpec &texts,
			const ButtonStyleSpec &buttons
		);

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

		/* TODO: 
		bool operator ==(const StyleBlock &rhs) const;
		bool operator !=(const StyleBlock &rhs) const;
		*/

		bool GetIsDefault() const;
		bool GetIsFullySpecified() const;
		StyleBlock Cascade(const StyleBlock &upper) const;
		Style Compute(std::optional<std::reference_wrapper<const Style>> parent) const;
	};

	inline StyleBlock::StyleBlock()
	{
	}

	inline StyleBlock::StyleBlock(const ColorStyleSpec &colors) :
		Colors(colors)
	{
	}

	inline StyleBlock::StyleBlock(const ModelStyleSpec &model) :
		Model(model)
	{
	}

	inline StyleBlock::StyleBlock(const LayoutStyleSpec &layout) :
		Layout(layout)
	{
	}

	inline StyleBlock::StyleBlock(const BoxingStyleSpec &boxing) :
		Boxing(boxing)
	{
	}

	inline StyleBlock::StyleBlock(const TextStyleSpec &texts) :
		Texts(texts)
	{
	}

	inline StyleBlock::StyleBlock(const ButtonStyleSpec &buttons) :
		Buttons(buttons)
	{
	}

	inline StyleBlock::StyleBlock
	(
		const ColorStyleSpec &colors,
		const ModelStyleSpec &model
	) :
		Colors(colors),
		Model(model)
	{
	}

	inline StyleBlock::StyleBlock
	(
		const ColorStyleSpec &colors,
		const BoxingStyleSpec &boxing
	) :
		Colors(colors),
		Boxing(boxing)
	{
	}

	inline StyleBlock::StyleBlock
	(
		const ColorStyleSpec &colors,
		const TextStyleSpec &texts
	) :
		Colors(colors),
		Texts(texts)
	{
	}

	inline StyleBlock::StyleBlock
	(
		const LayoutStyleSpec &layout,
		const BoxingStyleSpec &boxing
	) :
		Layout(layout),
		Boxing(boxing)
	{
	}

	inline StyleBlock::StyleBlock
	(
		const LayoutStyleSpec &layout,
		const TextStyleSpec &texts
	) :
		Layout(layout),
		Texts(texts)
	{
	}

	inline StyleBlock::StyleBlock
	(
		const BoxingStyleSpec &boxing,
		const TextStyleSpec &texts
	) :
		Boxing(boxing),
		Texts(texts)
	{
	}

	inline StyleBlock::StyleBlock
	(
		const ColorStyleSpec &colors,
		const ModelStyleSpec &model,
		const ButtonStyleSpec &buttons
	) :
		Colors(colors),
		Model(model),
		Buttons(buttons)
	{
	}

	inline StyleBlock::StyleBlock
	(
		const ColorStyleSpec &colors,
		const ModelStyleSpec &model,
		const TextStyleSpec &texts,
		const ButtonStyleSpec &buttons
	) :
		Colors(colors),
		Model(model),
		Texts(texts),
		Buttons(buttons)
	{
	}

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

	inline StyleBlock StyleBlock::Cascade(const StyleBlock &upper) const
	{
		return
			StyleBlock
			{
				Colors.Cascade(upper.Colors),
				Model.Cascade(upper.Model),
				Flows.Cascade(upper.Flows),
				Layout.Cascade(upper.Layout),
				Boxing.Cascade(upper.Boxing),
				Texts.Cascade(upper.Texts),
				Buttons.Cascade(upper.Buttons)
			};
	}
}

#endif
