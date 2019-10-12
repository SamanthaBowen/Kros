#ifndef Unicorn_Xr_Styling_FlowStyle_hpp
#define Unicorn_Xr_Styling_FlowStyle_hpp

#include "FlowSpec.hpp"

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

	struct FlowStyleSpec
	{
		OrientationSpec PreferredOrientation;
		HorizontalFlowSpec PreferredHorizontalFlow;
		VerticalFlowSpec PreferredVerticalFlow;
		
		constexpr explicit operator FlowStyle() const;
		
		/* TODO: 
		bool operator ==(const BoxingStyleSpec &rhs) const;
		bool operator !=(const BoxingStyleSpec &rhs) const;
		*/
		
		bool GetIsDefault() const;
		bool GetIsFullySpecified() const;
		FlowStyleSpec Cascade(const FlowStyleSpec &upper) const;
		FlowStyle Compute(std::optional<std::reference_wrapper<const FlowStyle>> parent) const;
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

	inline constexpr FlowStyleSpec::operator FlowStyle() const
	{
		return
			FlowStyle
			{
				Orientation(PreferredOrientation),
				HorizontalFlow(PreferredHorizontalFlow),
				VerticalFlow(PreferredVerticalFlow)
			};
	}

	/* TODO: 
	inline bool FlowStyleSpec::operator ==(const FlowStyleSpec &rhs) const
	{
		return
			(PreferredOrientation == rhs.PreferredOrientation) and
			(PreferredHorizontalFlow == rhs.PreferredHorizontalFlow) and
			(PreferredVerticalFlow == rhs.PreferredVerticalFlow);
	}
	
	inline bool FlowStyleSpec::operator !=(const FlowStyleSpec &rhs) const
	{
		return
			(PreferredOrientation != rhs.PreferredOrientation) or
			(PreferredHorizontalFlow != rhs.PreferredHorizontalFlow) or
			(PreferredVerticalFlow != rhs.PreferredVerticalFlow);
	}
	*/
	
	inline bool FlowStyleSpec::GetIsDefault() const
	{
		return
			(PreferredOrientation == OrientationSpec::Unspecified) and
			(PreferredHorizontalFlow == HorizontalFlowSpec::UnspecifiedHorizontal) and
			(PreferredVerticalFlow == VerticalFlowSpec::UnspecifiedVertical);
	}
	
	inline bool FlowStyleSpec::GetIsFullySpecified() const
	{
		return
			PreferredOrientation.GetIsFullySpecified() and
			PreferredHorizontalFlow.GetIsFullySpecified() and
			PreferredVerticalFlow.GetIsFullySpecified();
	}
	
	inline FlowStyleSpec FlowStyleSpec::Cascade(const FlowStyleSpec &upper) const
	{
		return
			FlowStyleSpec
			{
				PreferredOrientation.Cascade(upper.PreferredOrientation),
				PreferredHorizontalFlow.Cascade(upper.PreferredHorizontalFlow),
				PreferredVerticalFlow.Cascade(upper.PreferredVerticalFlow)
			};
	}
	
	inline FlowStyle FlowStyleSpec::Compute(std::optional<std::reference_wrapper<const FlowStyle>> parent) const
	{
		return
			FlowStyle
			{
				PreferredOrientation.Compute(parent ? parent->get().PreferredOrientation : std::optional<Orientation>(std::nullopt)),
				PreferredHorizontalFlow.Compute(parent ? parent->get().PreferredHorizontalFlow : std::optional<HorizontalFlow>(std::nullopt)),
				PreferredVerticalFlow.Compute(parent ? parent->get().PreferredVerticalFlow : std::optional<VerticalFlow>(std::nullopt))
			};
	}
}

#endif
