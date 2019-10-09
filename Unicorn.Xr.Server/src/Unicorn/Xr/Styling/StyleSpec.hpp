#ifndef Unicorn_Xr_Styling_StyleSpec_hpp
#define Unicorn_Xr_Styling_StyleSpec_hpp

#include "Style.hpp"

namespace Unicorn::Xr::Styling
{
	class StyleSpec
	{
		public:
			StyleSpec(const StyleBlock &block);
			~StyleSpec() = default;
			
			explicit operator StyleSpec() const;
			
			/* TODO: 
			bool operator ==(const StyleSpec &rhs) const;
			bool operator !=(const StyleSpec &rhs) const;
			*/
			
			bool GetIsFullySpecified() const;
			Style Calculate(const Style &parentStyle);
		private:
			std::unique_ptr<StyleBlock> mBlock;
	};
	
	inline StyleSpec::StyleSpec(const StyleBlock &block) :
		mBlock(std::make_unique<StyleBlock>(block))
	{
	}
	
	inline StyleSpec::operator StyleSpec() const
	{
		return Style { BoxingStyle(mBlock->Boxing), FlowStyle(mBlock->Flows) };
	}
	
	/* TODO: 
	inline bool StyleSpec::operator ==(const StyleSpec &rhs) const
	{
		if (mBlock == nullptr)
			return (rhs.mBlock == nullptr);
		else if (rhs.mBlock == nullptr)
			return false;
		else
			return *mBlock == *rhs.mBlock;
	}
	
	inline bool StyleSpec::operator !=(const StyleSpec &rhs) const
	{
		return !(*this == rhs);
	}
	*/
	
	inline bool StyleSpec::GetIsFullySpecified() const
	{
		return (mBlock ? mBlock->GetIsFullySpecified() : false);
	}
	
	inline Style StyleSpec::Calculate(const Style &parentStyle)
	{
		if (mBlock)
		{
			return
				Style
				{
					mBlock->Boxing.Calculate(parentStyle.Boxing),
					mBlock->Flows.Calculate(parentStyle.Flows)
				}
		}
		else
			return parentStyle;
	}
}

#endif
