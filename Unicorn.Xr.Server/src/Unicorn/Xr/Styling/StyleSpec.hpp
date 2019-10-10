#ifndef Unicorn_Xr_Styling_StyleSpec_hpp
#define Unicorn_Xr_Styling_StyleSpec_hpp

#include "Style.hpp"
#include "Stylesheet.hpp"

namespace Unicorn::Xr::Widgets
{
	class Widget;
}

namespace Unicorn::Xr::Styling
{
	class StyleSpec
	{
		public:
			StyleSpec(const StyleBlock &block);
			~StyleSpec() = default;
			
			/* TODO: 
			explicit operator Style() const;
			
			bool operator ==(const StyleSpec &rhs) const;
			bool operator !=(const StyleSpec &rhs) const;
			*/
			
			bool GetIsFullySpecified() const;
			Style Compute(Widgets::Widget *widget);
		private:
			std::unique_ptr<StyleBlock> mBlock;		// Never null.
	};
	
	inline StyleSpec::StyleSpec(const StyleBlock &block) :
		mBlock(std::make_unique<StyleBlock>(block))
	{
	}
	
	/* TODO: 
	inline StyleSpec::operator Style() const
	{
		return Compute(nullptr);
	}
	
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
		return mBlock->GetIsFullySpecified();
	}
}

#endif
