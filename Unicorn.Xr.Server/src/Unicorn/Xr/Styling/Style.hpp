#ifndef Unicorn_Xr_Styling_Style_hpp
#define Unicorn_Xr_Styling_Style_hpp

#include "BoxingStyle.hpp"
#include "FlowStyle.hpp"

namespace Unicorn::Xr::Styling
{
	struct Style
	{
		BoxingStyle Boxing;
		FlowStyle Flows;
	};
	
	struct StyleBlock
	{
		BoxingStyleSpec Boxing;
		FlowStyleSpec Flows;
		
		/* TODO: 
		bool operator ==(const StyleBlock &rhs) const;
		bool operator !=(const StyleBlock &rhs) const;
		*/
		
		bool GetIsFullySpecified() const;
	};
	
	inline bool StyleBlock::GetIsFullySpecified() const
	{
		return
			Boxing.GetIsFullySpecified() and
			Flows.GetIsFullySpecified();
	}
	
	/* TODO: 
	inline bool StyleBlock::operator ==(const StyleBlock &rhs) const
	{
		return
			(Boxing == rhs.Boxing) and
			(Flows == rhs.Flows);
	}
	
	inline bool StyleBlock::operator !=(const StyleBlock &rhs) const
	{
		return
			(Boxing != rhs.Boxing) or
			(Flows != rhs.Flows);
	}
	*/
}

#endif
