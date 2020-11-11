#ifndef Unicorn_Xr_Styling_Groups_FlowStyle_hpp
#define Unicorn_Xr_Styling_Groups_FlowStyle_hpp

#include <Unicorn/Utils/Hash/hash.hpp>

#include "../Flow.hpp"

namespace Unicorn::Xr::Styling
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
	struct hash<Unicorn::Xr::Styling::FlowStyle>
	{
		inline size_t operator ()(const Unicorn::Xr::Styling::FlowStyle &obj)
		{
			return obj.hash_code();
		}
	};
}

#endif
