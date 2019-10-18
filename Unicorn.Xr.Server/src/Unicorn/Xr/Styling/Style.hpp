#ifndef Unicorn_Xr_Styling_Style_hpp
#define Unicorn_Xr_Styling_Style_hpp

#include "ColorStyle.hpp"
#include "FlowStyleSpec.hpp"
#include "BoxingStyle.hpp"

namespace Unicorn::Xr::Styling
{
	struct Style
	{
		ColorStyle Colors;
		FlowStyle Flows;
		BoxingStyle Boxing;
	};
	
	struct StyleBlock
	{
		ColorStyleSpec Colors;
		FlowStyleSpec Flows;
		BoxingStyleSpec Boxing;
		
		StyleBlock();
		StyleBlock(ColorStyleSpec colors, FlowStyleSpec flows, BoxingStyleSpec boxing);
		StyleBlock(BoxingStyleSpec boxing);
		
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
	
	inline StyleBlock::StyleBlock()
	{
	}
	
	inline StyleBlock::StyleBlock(ColorStyleSpec colors, FlowStyleSpec flows, BoxingStyleSpec boxing) :
		Colors(colors),
		Flows(flows),
		Boxing(boxing)
	{
	}
	
	inline StyleBlock::StyleBlock(BoxingStyleSpec boxing) :
		Boxing(boxing)
	{
		
	}
	
	inline StyleBlock::operator Style() const
	{
		return
			Style
			{
				ColorStyle(Colors), FlowStyle(Flows), BoxingStyle(Boxing)
			};
	}
	
	inline bool StyleBlock::GetIsDefault() const
	{
		return
			Colors.GetIsDefault() and
			Flows.GetIsDefault() and
			Boxing.GetIsDefault();
	}
	
	inline bool StyleBlock::GetIsFullySpecified() const
	{
		return
			Colors.GetIsFullySpecified() and
			Flows.GetIsFullySpecified() and
			Boxing.GetIsFullySpecified();
	}
	
	/* TODO: 
	inline bool StyleBlock::operator ==(const StyleBlock &rhs) const
	{
		return
			(Colors == rhs.Colors) and
			(Flows == rhs.Flows) and
			(Boxing == rhs.Boxing);
	}
	
	inline bool StyleBlock::operator !=(const StyleBlock &rhs) const
	{
		return
			(Colors != rhs.Colors) or
			(Flows != rhs.Flows) or
			(Boxing != rhs.Boxing);
	}
	*/
	
	inline StyleBlock StyleBlock::Cascade(const StyleBlock &upper) const
	{
		return
			StyleBlock
			{
				Colors.Cascade(upper.Colors),
				Flows.Cascade(upper.Flows),
				Boxing.Cascade(upper.Boxing)
			};
	}
	
	inline Style StyleBlock::Compute(std::optional<std::reference_wrapper<const Style>> parent)
	{
		const auto colorStyle = Colors.Compute(parent ? parent->get().Colors : std::optional<const ColorStyle>(std::nullopt));
		const auto flowStyle = Flows.Compute(parent ? parent->get().Flows : std::optional<const FlowStyle>(std::nullopt));
		
		return
			Style
			{
				colorStyle,
				flowStyle,
				Boxing.Compute(colorStyle, flowStyle.GetPreferredFlow(), parent ? parent->get().Boxing : std::optional<const BoxingStyle>(std::nullopt))
			};
	}
}

#endif
