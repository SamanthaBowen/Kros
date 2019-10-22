#ifndef Unicorn_Xr_Styling_Stylesheet_hpp
#define Unicorn_Xr_Styling_Stylesheet_hpp

#include <typeindex>
#include <map>
#include <unordered_set>
#include <unordered_map>

#include <Unicorn/Utils/Pointers/value_ptr.hpp>

#include "Style.hpp"
#include "StyleTag.hpp"
#include "StylePseudoTag.hpp"

namespace Unicorn::Xr::Widgets
{
	class Widget;
}

namespace Unicorn::Xr::Styling
{
	class StyleSelector
	{
		public:
			static StyleSelector GetUniversalSelector();
			static StyleSelector GetTagSelector(StyleTag tag);
			static StyleSelector GetPseudoTagSelector(StylePseudoTag tag);
			
			template <typename T>
			static StyleSelector GetTypeSelector();
			
			StyleSelector() = default;
			StyleSelector(StyleTag type);
			StyleSelector(StylePseudoTag type);
			
			bool operator ==(const StyleSelector &rhs) const;
			bool operator !=(const StyleSelector &rhs) const;
			
			// TODO: Replace with operator <=>
			int compare(const StyleSelector &rhs) const;
			
			bool operator <(const StyleSelector &rhs) const;
			
			StyleSelector operator &(const StyleSelector &rhs) const&;
			StyleSelector operator &(StyleSelector &&rhs) &&;
			
			size_t hash_code() const;
			std::string to_string() const;
			
			StyleSelector GetAsContainerSelector() const;
			bool Selects(const Widgets::Widget *widget) const;
		private:
			static std::unordered_map<std::type_index, bool (*)(const Widgets::Widget *)> sIsFunctions;
			
			std::unordered_set<StyleTag> mTags;
			std::unordered_set<StylePseudoTag> mPseudoTags;
			std::unordered_set<std::type_index> mTypes;
			Utils::value_ptr<StyleSelector> mContainerSelector;
			
			StyleSelector(std::type_index type);
	};
	
	inline StyleSelector StyleSelector::GetUniversalSelector()
	{
		return StyleSelector();
	}
	
	inline StyleSelector StyleSelector::GetTagSelector(StyleTag tag)
	{
		return StyleSelector(tag);
	}
	
	inline StyleSelector StyleSelector::GetPseudoTagSelector(StylePseudoTag tag)
	{
		return StyleSelector(tag);
	}
	
	template <typename T>
	inline StyleSelector StyleSelector::GetTypeSelector()
	{
		std::type_index type = typeid(T);
		
		if (sIsFunctions.count(type) <= 0)
			sIsFunctions.emplace(type, [](const Widgets::Widget *w) -> bool { return dynamic_cast<const T *>(w); });
		
		return StyleSelector(type);
	}
	
	inline bool StyleSelector::operator ==(const StyleSelector &rhs) const
	{
		return
			std::equal(mTags.begin(), mTags.end(), rhs.mTags.begin(), rhs.mTags.end()) and
			std::equal(mPseudoTags.begin(), mPseudoTags.end(), rhs.mPseudoTags.begin(), rhs.mPseudoTags.end()) and
			std::equal(mTypes.begin(), mTypes.end(), rhs.mTypes.begin(), rhs.mTypes.end()) and
			(mContainerSelector == rhs.mContainerSelector);
	}
	
	inline bool StyleSelector::operator !=(const StyleSelector &rhs) const
	{
		return !(*this == rhs);
	}
	
	inline int StyleSelector::compare(const StyleSelector &rhs) const
	{
		// Tags have the 1st highest specificty
		if (mTags.size() < rhs.mTags.size())
			return -1;
		else if (mTags.size() > rhs.mTags.size())
			return 1;
		else
		{
			if (std::lexicographical_compare(mTags.begin(), mTags.end(), rhs.mTags.begin(), rhs.mTags.end()))
				return -1;
			else if (std::lexicographical_compare(rhs.mTags.begin(), rhs.mTags.end(), mTags.begin(), mTags.end()))
				return 1;
		}
		
		// Pseudo Tags have the 2nd highest specificity.
		// TODO: Use mPseudoTags.size() <=> rhs.mPseudoTags.size()
		if (mPseudoTags.size() < rhs.mPseudoTags.size())
			return -1;
		else if (mPseudoTags.size() > rhs.mPseudoTags.size())
			return 1;
		else
		{
			if (std::lexicographical_compare(mPseudoTags.begin(), mPseudoTags.end(), rhs.mPseudoTags.begin(), rhs.mPseudoTags.end()))
				return -1;
			else if (std::lexicographical_compare(rhs.mPseudoTags.begin(), rhs.mPseudoTags.end(), mPseudoTags.begin(), mPseudoTags.end()))
				return 1;
		}
		
		// Types have the 3rd highest specificity.
		// TODO: Use mTypes.size() <=> rhs.mTypes.size()
		if (mTypes.size() < rhs.mTypes.size())
			return -1;
		else if (mTypes.size() > rhs.mTypes.size())
			return 1;
		else
		{
			if (std::lexicographical_compare(mTypes.begin(), mTypes.end(), rhs.mTypes.begin(), rhs.mTypes.end()))
				return -1;
			else if (std::lexicographical_compare(rhs.mTypes.begin(), rhs.mTypes.end(), mTypes.begin(), mTypes.end()))
				return 1;
		}
		
		// Container Selectors have the lowest specificity.
		return
			mContainerSelector ?
				(rhs.mContainerSelector ? mContainerSelector->compare(*rhs.mContainerSelector) : 1) :
				(rhs.mContainerSelector ? -1 : 0);
	}
	
	inline bool StyleSelector::operator <(const StyleSelector &rhs) const
	{
		return compare(rhs) < 0;
	}
	
	inline size_t StyleSelector::hash_code() const
	{
		return
			Utils::combined_hash
			(
				Utils::wrap_collection_to_hash(mTags),
				Utils::wrap_collection_to_hash(mPseudoTags),
				Utils::wrap_collection_to_hash(mTypes),
				mContainerSelector
			);
	}
	
	inline StyleSelector StyleSelector::GetAsContainerSelector() const
	{
		StyleSelector result;
		
		result.mContainerSelector = *this;
		
		return result;
	}
}

namespace std
{
	template <>
	struct hash<Unicorn::Xr::Styling::StyleSelector>
	{
		size_t operator ()(const Unicorn::Xr::Styling::StyleSelector &obj) const
		{
			return obj.hash_code();
		}
	};
}

namespace Unicorn::Xr::Styling
{
	class Stylesheet
	{
		public:
			class Builder
			{
				friend Stylesheet;
				
				public:
					Builder() = default;
					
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
			StyleBlock GetCascadedBlock(const Widgets::Widget *widget) const;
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
