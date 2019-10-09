#ifndef Unicorn_Xr_Styling_FlowStyle_hpp
#define Unicorn_Xr_Styling_FlowStyle_hpp

#include "FlowSpec.hpp"

namespace Unicorn::Xr::Styling
{
	struct FlowStyleSpec
	{
		OrientationSpec PreferredOrientation;
		HorizontalFlowSpec PreferredHorizontalFlow;
		VerticalFlowSpec PreferredVerticalFlow;
		
		/* TODO: 
		bool operator ==(const BoxingStyleSpec &rhs) const;
		bool operator !=(const BoxingStyleSpec &rhs) const;
		*/
		
		bool GetIsFullySpecified() const;
	};
	
	struct FlowStyle
	{
		Orientation PreferredOrientation;
		HorizontalFlow PreferredHorizontalFlow;
		VerticalFlow PreferredVerticalFlow;
	};
	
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
	
	inline bool FlowStyleSpec::GetIsFullySpecified() const
	{
		return
			PreferredOrientation.GetIsFullySpecified() and
			PreferredHorizontalFlow.GetIsFullySpecified() and
			PreferredVerticalFlow.GetIsFullySpecified();
	}
}

#endif
