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
			StyleSpec();
			StyleSpec(const StyleBlock &block);
			~StyleSpec() = default;
			
			/* TODO: 
			explicit operator Style() const;
			
			bool operator ==(const StyleSpec &rhs) const;
			bool operator !=(const StyleSpec &rhs) const;
			*/
			
			StyleBlock GetBlock() const;
			
			bool GetIsFullySpecified() const;
			std::optional<Style> TryCompute(const Widgets::Widget *widget) const;
		private:
			std::unique_ptr<StyleBlock> mBlock;		// NOTE: Only Null when equivilant to default Block.
	};
	
	/* TODO: 
	inline StyleSpec::operator Style() const
	{
		return TryCompute(nullptr).value();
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
		return mBlock ? mBlock->GetIsFullySpecified() : false;
	}
}

#endif
