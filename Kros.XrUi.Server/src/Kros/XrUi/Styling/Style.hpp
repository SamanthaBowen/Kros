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

#ifndef Kros_XrUi_Styling_Style_hpp
#define Kros_XrUi_Styling_Style_hpp

#include <Kros/Utils/Hash/hash.hpp>

#include "Groups/ColorStyle.hpp"
#include "Groups/ModelStyle.hpp"
#include "Groups/FlowStyle.hpp"
#include "Groups/BoxingStyle.hpp"
#include "Groups/LayoutStyle.hpp"
#include "Groups/TextStyle.hpp"
#include "Groups/ButtonStyle.hpp"

namespace Kros::XrUi::Styling
{
	//! \brief A set of properties that affect the appearance of StylableEntities.
	struct Style
	{
		ColorStyle Colors;
		ModelStyle Model;
		FlowStyle Flows;
		LayoutStyle Layout;
		BoxingStyle Boxing;
		TextStyle Texts;
		ButtonStyle Buttons;

		Style() = default;

		Style
		(
			const ColorStyle &colors, const ModelStyle &model,
			const FlowStyle &flows, const LayoutStyle &layout,
			const BoxingStyle &boxing, const TextStyle &texts, const ButtonStyle &buttons
		);

		bool operator ==(const Style &rhs) const;
		bool operator !=(const Style &rhs) const;

		size_t hash_code() const;
	};

	inline Style::Style
	(
		const ColorStyle &colors, const ModelStyle &model,
		const FlowStyle &flows, const LayoutStyle &layout, const BoxingStyle &boxing,
		const TextStyle &texts, const ButtonStyle &buttons
	) :
		Colors(colors), Model(model),
		Flows(flows), Layout(layout), Boxing(boxing),
		Texts(texts), Buttons(buttons)
	{
	}

	inline bool Style::operator ==(const Style &rhs) const
	{
		return
			Colors == rhs.Colors and
			Model == rhs.Model and
			Flows == rhs.Flows and
			Layout == rhs.Layout and
			Boxing == rhs.Boxing and
			Texts == rhs.Texts and
			Buttons == rhs.Buttons;
	}

	inline bool Style::operator !=(const Style &rhs) const
	{
		return !(*this == rhs);
	}

	inline size_t Style::hash_code() const
	{
		return
			Utils::combined_hash
			(
				Colors,
				Model,
				Flows,
				Layout,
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
	struct hash<Kros::XrUi::Styling::Style>
	{
		inline size_t operator ()(const Kros::XrUi::Styling::Style &obj)
		{
			return obj.hash_code();
		}
	};
}

#endif
