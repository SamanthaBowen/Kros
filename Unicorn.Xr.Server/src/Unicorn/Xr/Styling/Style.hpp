#ifndef Unicorn_Xr_Styling_Style_hpp
#define Unicorn_Xr_Styling_Style_hpp

#include <Unicorn/Utils/Hash/hash.hpp>

#include "Groups/ColorStyle.hpp"
#include "Groups/ModelStyle.hpp"
#include "Groups/FlowStyleSpec.hpp"
#include "Groups/BoxingStyle.hpp"
#include "Groups/TextStyle.hpp"
#include "Groups/ButtonStyle.hpp"

namespace Unicorn::Xr::Styling
{
	struct Style
	{
		ColorStyle Colors;
		ModelStyle Model;
		FlowStyle Flows;
		BoxingStyle Boxing;
		TextStyle Texts;
		ButtonStyle Buttons;

		Style() = default;
		Style(const ColorStyle &colors, const ModelStyle &model, const FlowStyle &flows, const BoxingStyle &boxing, const TextStyle &texts, const ButtonStyle &buttons);

		bool operator ==(const Style &rhs) const;
		bool operator !=(const Style &rhs) const;

		size_t hash_code() const;
	};

	inline Style::Style(const ColorStyle &colors, const ModelStyle &model, const FlowStyle &flows, const BoxingStyle &boxing, const TextStyle &texts, const ButtonStyle &buttons) :
		Colors(colors), Model(model), Flows(flows), Boxing(boxing), Texts(texts), Buttons(buttons)
	{
	}

	inline bool Style::operator ==(const Style &rhs) const
	{
		return
			Colors == rhs.Colors and
			Model == rhs.Model and
			Flows == rhs.Flows and
			Boxing == rhs.Boxing and
			Texts == rhs.Texts and
			Buttons == rhs.Buttons;
	}

	inline bool Style::operator !=(const Style &rhs) const
	{
		return
			Colors != rhs.Colors or
			Model != rhs.Model or
			Flows != rhs.Flows or
			Boxing != rhs.Boxing or
			Texts != rhs.Texts or
			Buttons != rhs.Buttons;
	}

	inline size_t Style::hash_code() const
	{
		return
			Utils::combined_hash
			(
				Colors,
				Model,
				Flows,
				Boxing,
				Texts,
				Buttons
			);
	}

	inline size_t hash_value(const Style &obj)
	{
		return obj.hash_code();
	}

	struct StyleBlock
	{
		ColorStyleSpec Colors;
		ModelStyleSpec Model;
		FlowStyleSpec Flows;
		BoxingStyleSpec Boxing;
		TextStyleSpec Texts;
		ButtonStyleSpec Buttons;

		StyleBlock();
		StyleBlock(const ColorStyleSpec &colors);
		StyleBlock(const ModelStyleSpec &model);
		StyleBlock(const BoxingStyleSpec &boxing);
		StyleBlock(const TextStyleSpec &texts);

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
			const BoxingStyleSpec &boxing,
			const TextStyleSpec &texts
		);

		StyleBlock
		(
			const ColorStyleSpec &colors,
			const ModelStyleSpec &model,
			const FlowStyleSpec &flows,
			const BoxingStyleSpec &boxing,
			const TextStyleSpec &texts,
			const ButtonStyleSpec &buttons
		);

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

	inline StyleBlock::StyleBlock(const BoxingStyleSpec &boxing) :
		Boxing(boxing)
	{
	}

	inline StyleBlock::StyleBlock(const TextStyleSpec &texts) :
		Texts(texts)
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
		const FlowStyleSpec &flows,
		const BoxingStyleSpec &boxing,
		const TextStyleSpec &texts,
		const ButtonStyleSpec &buttons
	) :
		Colors(colors),
		Model(model),
		Flows(flows),
		Boxing(boxing),
		Texts(texts),
		Buttons(buttons)
	{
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
				Boxing.Cascade(upper.Boxing),
				Texts.Cascade(upper.Texts),
				Buttons.Cascade(upper.Buttons)
			};
	}
}

namespace std
{
	template <>
	struct hash<Unicorn::Xr::Styling::Style>
	{
		inline size_t operator ()(const Unicorn::Xr::Styling::Style &obj)
		{
			return obj.hash_code();
		}
	};
}

#endif
