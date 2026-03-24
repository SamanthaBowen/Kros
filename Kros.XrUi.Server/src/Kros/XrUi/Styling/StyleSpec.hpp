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

#ifndef Kros_XrUi_Styling_StyleSpec_hpp
#define Kros_XrUi_Styling_StyleSpec_hpp

#include <Kros/Utils/Pointers/value_ptr.hpp>

#include "Style.hpp"
#include "StyleTag.hpp"
#include "Stylesheet.hpp"

namespace Kros::XrUi
{
	class StylableEntity;
}

namespace Kros::XrUi::Styling
{
	//! \brief Specification of a StylableEntity's Style.
	class StyleSpec
	{
		public:
			StyleSpec();
			StyleSpec(StyleTag tag);
			StyleSpec(const StyleBlock &block);
			StyleSpec(std::initializer_list<StyleTag> tags, const StyleBlock &block);
			StyleSpec(const std::unordered_set<StyleTag> &tags, const StyleBlock &block);
			~StyleSpec() = default;
			
			/* TODO: 
			explicit operator Style() const;
			
			bool operator ==(const StyleSpec &rhs) const;
			bool operator !=(const StyleSpec &rhs) const;
			*/
			
			StyleBlock GetBlock() const;
			const std::unordered_set<StyleTag> &GetTags() const;
			
			bool GetIsFullySpecified() const;
		private:
			Utils::value_ptr<StyleBlock> mBlock;	// NOTE: Only Null when equivilant to default Block.
			std::unordered_set<StyleTag> mTags;
	};
	
	/* TODO: 
	inline StyleSpec::operator Style() const
	{
		return TryCompute(nullptr).value();
	}
	
	inline bool StyleSpec::operator ==(const StyleSpec &rhs) const
	{
		return
			(mBlock == rhs.mBlock) and
			std::equal(mTags.begin(), mTags.end(), rhs.mTags.begin(), rhs.mTags.end());
	}
	
	inline bool StyleSpec::operator !=(const StyleSpec &rhs) const
	{
		return
			(mBlock != rhs.mBlock) and
			!std::equal(mTags.begin(), mTags.end(), rhs.mTags.begin(), rhs.mTags.end());
	}
	*/
	
	inline const std::unordered_set<StyleTag> &StyleSpec::GetTags() const
	{
		return mTags;
	}
	
	inline bool StyleSpec::GetIsFullySpecified() const
	{
		return mBlock ? mBlock->GetIsFullySpecified() : false;
	}
}

#endif
