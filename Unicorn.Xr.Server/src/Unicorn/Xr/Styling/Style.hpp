#ifndef Unicorn_Xr_Styling_Style_hpp
#define Unicorn_Xr_Styling_Style_hpp

#include "Groups/ColorStyle.hpp"
#include "Groups/ModelStyle.hpp"
#include "Groups/FlowStyleSpec.hpp"
#include "Groups/BoxingStyle.hpp"
#include "Groups/TextStyle.hpp"

namespace Unicorn::Xr::Styling
{
	struct Style
	{
		ColorStyle Colors;
		ModelStyle Model;
		FlowStyle Flows;
		BoxingStyle Boxing;
		TextStyle Texts;
	};
	
	struct StyleBlock
	{
		ColorStyleSpec Colors;
		ModelStyleSpec Model;
		FlowStyleSpec Flows;
		BoxingStyleSpec Boxing;
		TextStyleSpec Texts;
		
		StyleBlock();
		StyleBlock(const ColorStyleSpec &colors);
		StyleBlock(const BoxingStyleSpec &boxing);
		StyleBlock(const TextStyleSpec &texts);
		
		StyleBlock
		(
			const ColorStyleSpec &colors,
			const ModelStyleSpec &model
		);
		
		StyleBlock
		(
			const ColorStyleSpec &colors,
			const ModelStyleSpec &model,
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
	
	inline StyleBlock::StyleBlock(const ColorStyleSpec &colors) :
		Colors(colors)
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
		const ModelStyleSpec &model
	) :
		Colors(colors),
		Model(model)
	{
	}
	
	inline StyleBlock::StyleBlock
	(
		const ColorStyleSpec &colors,
		const ModelStyleSpec &model,
		const FlowStyleSpec &flows,
		const BoxingStyleSpec &boxing,
		const TextStyleSpec &texts
	) :
		Colors(colors),
		Model(model),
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
			Model.GetIsDefault() and
			Flows.GetIsDefault() and
			Boxing.GetIsDefault() and
			Texts.GetIsDefault();
	}
	
	inline bool StyleBlock::GetIsFullySpecified() const
	{
		return
			Colors.GetIsFullySpecified() and
			Model.GetIsFullySpecified() and
			Flows.GetIsFullySpecified() and
			Boxing.GetIsFullySpecified() and
			Texts.GetIsFullySpecified();
	}
	
	/* TODO: 
	inline bool StyleBlock::operator ==(const StyleBlock &rhs) const
	{
		return
			(Colors == rhs.Colors) and
			(Model == rhs.Model) and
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
				Model.Cascade(upper.Model),
				Flows.Cascade(upper.Flows),
				Boxing.Cascade(upper.Boxing),
				Texts.Cascade(upper.Texts)
			};
	}
}

#endif
