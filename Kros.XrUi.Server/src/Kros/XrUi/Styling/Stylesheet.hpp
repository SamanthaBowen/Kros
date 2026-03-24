/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#ifndef Kros_XrUi_Styling_Stylesheet_hpp
#define Kros_XrUi_Styling_Stylesheet_hpp

#include <map>

#include "StyleBlock.hpp"
#include "StyleSelector.hpp"
#include "detail/StyleKey.hpp"
#include "detail/StyleKeyMask.hpp"

namespace Kros::XrUi
{
	class StylableEntity;
}

namespace Kros::XrUi::Styling
{
	class StyleSelector;

	// TODO: Stylesheet Priority

	/*!
		\brief A set of StyleBlocks paired with StyleSelectors.

		This is analogous to CSS's stylesheet.
	*/
	class Stylesheet
	{
		friend StylableEntity;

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
			detail::StyleKeyMask mKeyMask;
			mutable std::optional<StyleBlock> mUniversalBlockCached;
			mutable std::unordered_map<detail::StyleKey, StyleBlock> mBlocksByKeyCascaded;

			StyleBlock GenerateCascadedBlock(const StylableEntity *entity) const;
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
