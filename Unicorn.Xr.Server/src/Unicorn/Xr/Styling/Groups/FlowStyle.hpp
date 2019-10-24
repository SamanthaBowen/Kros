#ifndef Unicorn_Xr_Styling_Groups_FlowStyle_hpp
#define Unicorn_Xr_Styling_Groups_FlowStyle_hpp

#include "../Flow.hpp"

namespace Unicorn::Xr::Styling
{
	struct FlowStyle
	{
		Orientation PreferredOrientation;
		HorizontalFlow PreferredHorizontalFlow;
		VerticalFlow PreferredVerticalFlow;
		
		constexpr FlowStyle();
		constexpr FlowStyle(Orientation preferredOrientation, HorizontalFlow preferredHorizontalFlow, VerticalFlow preferredVerticalFlow);
		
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

#endif
