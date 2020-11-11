#ifndef Unicorn_Xr_Styling_Style_hpp
#define Unicorn_Xr_Styling_Style_hpp

#include <Unicorn/Utils/Hash/hash.hpp>

#include "Groups/ColorStyle.hpp"
#include "Groups/ModelStyle.hpp"
#include "Groups/BoxingStyle.hpp"
#include "Groups/TextStyle.hpp"
#include "Groups/ButtonStyle.hpp"

namespace Unicorn::Xr::Styling
{
	//! \brief A set of properties that affect the appearance of StylableEntities.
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
