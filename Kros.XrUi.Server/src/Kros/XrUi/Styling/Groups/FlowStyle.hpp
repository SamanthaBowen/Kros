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

#ifndef Kros_XrUi_Styling_Groups_FlowStyle_hpp
#define Kros_XrUi_Styling_Groups_FlowStyle_hpp

#include <Kros/Utils/Hash/hash.hpp>

#include "../Flow.hpp"

namespace Kros::XrUi::Styling
{
	struct FlowStyle
	{
		Orientation PreferredOrientation;		//!< The preferred flow orientation.
		HorizontalFlow PreferredHorizontalFlow;	//!< The preferred flow when content is oriented horizontally.
		VerticalFlow PreferredVerticalFlow;		//!< The preferred flow when content is oriented vertically.

		constexpr FlowStyle();
		constexpr FlowStyle(Orientation preferredOrientation, HorizontalFlow preferredHorizontalFlow, VerticalFlow preferredVerticalFlow);

		bool operator ==(const FlowStyle &rhs) const;
		bool operator !=(const FlowStyle &rhs) const;

		size_t hash_code() const;

		constexpr Flow GetPreferredFlow() const;
	};

	inline constexpr FlowStyle::FlowStyle() :
		PreferredOrientation(Orientation::Horizontal),
		PreferredHorizontalFlow(HorizontalFlow::LtrTtb),
		PreferredVerticalFlow(VerticalFlow::TtbLtr)
	{
	}

	inline constexpr FlowStyle::FlowStyle(Orientation preferredOrientation, HorizontalFlow preferredHorizontalFlow, VerticalFlow preferredVerticalFlow) :
		PreferredOrientation(preferredOrientation),
		PreferredHorizontalFlow(preferredHorizontalFlow),
		PreferredVerticalFlow(preferredVerticalFlow)
	{
	}

	inline bool FlowStyle::operator ==(const FlowStyle &rhs) const
	{
		return
			PreferredOrientation == rhs.PreferredOrientation and
			PreferredHorizontalFlow == rhs.PreferredHorizontalFlow and
			PreferredVerticalFlow == rhs.PreferredVerticalFlow;
	}

	inline bool FlowStyle::operator !=(const FlowStyle &rhs) const
	{
		return
			PreferredOrientation != rhs.PreferredOrientation or
			PreferredHorizontalFlow != rhs.PreferredHorizontalFlow or
			PreferredVerticalFlow != rhs.PreferredVerticalFlow;
	}

	inline size_t FlowStyle::hash_code() const
	{
		return Utils::combined_hash(PreferredOrientation, PreferredHorizontalFlow, PreferredVerticalFlow);
	}

	inline constexpr Flow FlowStyle::GetPreferredFlow() const
	{
		switch (PreferredOrientation)
		{
			case Orientation::Horizontal:
				return PreferredHorizontalFlow;
			case Orientation::Vertical:
				return PreferredVerticalFlow;
		}
	}
}

namespace std
{
	template <>
	struct hash<Kros::XrUi::Styling::FlowStyle>
	{
		inline size_t operator ()(const Kros::XrUi::Styling::FlowStyle &obj)
		{
			return obj.hash_code();
		}
	};
}

#endif
