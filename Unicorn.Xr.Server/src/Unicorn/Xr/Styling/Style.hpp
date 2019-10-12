#ifndef Unicorn_Xr_Styling_Style_hpp
#define Unicorn_Xr_Styling_Style_hpp

#include "BoxingStyle.hpp"
#include "FlowStyle.hpp"

namespace Unicorn::Xr::Styling
{
	struct Style
	{
		FlowStyle Flows;
		BoxingStyle Boxing;
	};
	
	struct StyleBlock
	{
		FlowStyleSpec Flows;
		BoxingStyleSpec Boxing;
		
		explicit operator Style() const;
		
		/* TODO: 
		bool operator ==(const StyleBlock &rhs) const;
		bool operator !=(const StyleBlock &rhs) const;
		*/
		
		bool GetIsDefault() const;
		bool GetIsFullySpecified() const;
		StyleBlock Cascade(const StyleBlock &upper) const;
		Style Compute(std::optional<std::reference_wrapper<const Style>> parent);
	};
	
	inline StyleBlock::operator Style() const
	{
		return
			Style
			{
				FlowStyle(Flows), BoxingStyle(Boxing)
			};
	}
	
	inline bool StyleBlock::GetIsDefault() const
	{
		return
			Flows.GetIsDefault() and
			Boxing.GetIsDefault();
	}
	
	inline bool StyleBlock::GetIsFullySpecified() const
	{
		return
			Flows.GetIsFullySpecified() and
			Boxing.GetIsFullySpecified();
	}
	
	/* TODO: 
	inline bool StyleBlock::operator ==(const StyleBlock &rhs) const
	{
		return
			(Flows == rhs.Flows) and
			(Boxing == rhs.Boxing);
	}
	
	inline bool StyleBlock::operator !=(const StyleBlock &rhs) const
	{
		return
			(Flows != rhs.Flows) or
			(Boxing != rhs.Boxing);
	}
	*/
	
	inline StyleBlock StyleBlock::Cascade(const StyleBlock &upper) const
	{
		return
			StyleBlock
			{
				Flows.Cascade(upper.Flows),
				Boxing.Cascade(upper.Boxing)
			};
	}
	
	inline Style StyleBlock::Compute(std::optional<std::reference_wrapper<const Style>> parent)
	{
		const auto flowStyle = Flows.Compute(parent ? parent->get().Flows : std::optional<FlowStyle>(std::nullopt));
		
		return
			Style
			{
				flowStyle,
				Boxing.Compute(flowStyle.GetPreferredFlow(), parent ? parent->get().Boxing : std::optional<BoxingStyle>(std::nullopt))
			};
	}
}

#endif
