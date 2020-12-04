#ifndef Unicorn_Xr_Styling_Stylesheet_hpp
#define Unicorn_Xr_Styling_Stylesheet_hpp

#include <map>

#include "StyleBlock.hpp"
#include "StyleSelector.hpp"

namespace Unicorn::Xr
{
	class StylableEntity;
}

namespace Unicorn::Xr::Styling
{
	class StyleSelector;

	// TODO: Stylesheet Priority

	/*!
		\brief A set of StyleBlocks paired with StyleSelectors.

		This is analogous to CSS's stylesheet.
	*/
	class Stylesheet
	{
		public:
			class Builder
			{
				friend Stylesheet;
				
				public:
					Builder();
					
					Builder &AddBlock(StyleSelector selector, const StyleBlock &block) &;
					Builder &&AddBlock(StyleSelector selector, const StyleBlock &block) &&;
				private:
					std::map<StyleSelector, StyleBlock> mBlocksBySelector;
					
					void AddBlockImpl(StyleSelector selector, const StyleBlock &block);
			};
			
			static std::shared_ptr<Stylesheet> CreateDefaultStylesheet();
			
			Stylesheet(Builder &&builder);
			
			bool GetIsFullySpecified() const;
			StyleBlock GetUniversalBlock() const;
			StyleBlock GetRootCascadedBlock() const;
			StyleBlock GetCascadedBlock(const StylableEntity *entity) const;
		private:
			std::map<StyleSelector, StyleBlock> mBlocksBySelector;
	};
	
	inline Stylesheet::Builder &Stylesheet::Builder::AddBlock(StyleSelector selector, const StyleBlock &block) &
	{
		AddBlockImpl(selector, block);
		return *this;
	}
	
	inline Stylesheet::Builder &&Stylesheet::Builder::AddBlock(StyleSelector selector, const StyleBlock &block) &&
	{
		AddBlockImpl(selector, block);
		return std::move(*this);
	}
}

#endif
