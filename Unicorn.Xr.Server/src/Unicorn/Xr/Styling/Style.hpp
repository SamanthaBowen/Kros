#ifndef Unicorn_Xr_Styling_Style_hpp
#define Unicorn_Xr_Styling_Style_hpp

#include "ColorStyle.hpp"
#include "FlowStyleSpec.hpp"
#include "BoxingStyle.hpp"
#include "TextStyle.hpp"

namespace Unicorn::Xr::Styling
{
	struct Style
	{
		ColorStyle Colors;
		FlowStyle Flows;
		BoxingStyle Boxing;
		TextStyle Texts;
	};
	
	struct StyleBlock
	{
		ColorStyleSpec Colors;
		FlowStyleSpec Flows;
		BoxingStyleSpec Boxing;
		TextStyleSpec Texts;
		
		StyleBlock();
		StyleBlock(const BoxingStyleSpec &boxing);
		StyleBlock(const TextStyleSpec &texts);
		
		StyleBlock
		(
			const ColorStyleSpec &colors,
			const FlowStyleSpec &flows,
			const BoxingStyleSpec &boxing,
			const TextStyleSpec &texts
		);
		
		explicit operator Style() const;
		
		/* TODO: 
		bool operator ==(const StyleBlock &rhs) const;
		bool operator !=(const StyleBlock &rhs) const;
		*/
		
		bool GetIsDefault() const;
		bool GetIsFullySpecified() const;
		StyleBlock Cascade(const StyleBlock &upper) const;
		Style Compute(std::optional<std::reference_wrapper<const Style>> parent) const;
	};
	
	inline StyleBlock::StyleBlock()
	{
	}
	
	inline StyleBlock::StyleBlock(const BoxingStyleSpec &boxing) :
		Boxing(boxing)
	{
	}
	
	inline StyleBlock::StyleBlock(const TextStyleSpec &texts) :
		Texts(texts)
	{
	}
	
	inline StyleBlock::StyleBlock
	(
		const ColorStyleSpec &colors,
		const FlowStyleSpec &flows,
		const BoxingStyleSpec &boxing,
		const TextStyleSpec &texts
	) :
		Colors(colors),
		Flows(flows),
		Boxing(boxing),
		Texts(texts)
	{
	}
	
	inline StyleBlock::operator Style() const
	{
		return Compute(std::nullopt);
	}
	
	inline bool StyleBlock::GetIsDefault() const
	{
		return
			Colors.GetIsDefault() and
			Flows.GetIsDefault() and
			Boxing.GetIsDefault() and
			Texts.GetIsDefault();
	}
	
	inline bool StyleBlock::GetIsFullySpecified() const
	{
		return
			Colors.GetIsFullySpecified() and
			Flows.GetIsFullySpecified() and
			Boxing.GetIsFullySpecified() and
			Texts.GetIsFullySpecified();
	}
	
	/* TODO: 
	inline bool StyleBlock::operator ==(const StyleBlock &rhs) const
	{
		return
			(Colors == rhs.Colors) and
			(Flows == rhs.Flows) and
			(Boxing == rhs.Boxing) and
			(Texts == rhs.Texts);
	}
	
	inline bool StyleBlock::operator !=(const StyleBlock &rhs) const
	{
		return !(*this == rhs);
	}
	*/
	
	inline StyleBlock StyleBlock::Cascade(const StyleBlock &upper) const
	{
		return
			StyleBlock
			{
				Colors.Cascade(upper.Colors),
				Flows.Cascade(upper.Flows),
				Boxing.Cascade(upper.Boxing),
				Texts.Cascade(upper.Texts)
			};
	}
}

#endif
