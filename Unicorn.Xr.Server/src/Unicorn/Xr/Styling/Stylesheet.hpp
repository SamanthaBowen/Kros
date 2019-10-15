#ifndef Unicorn_Xr_Styling_Stylesheet_hpp
#define Unicorn_Xr_Styling_Stylesheet_hpp

#include <typeindex>
#include <map>
#include <unordered_set>
#include <unordered_map>

#include <Unicorn/Utils/Pointers/value_ptr.hpp>

#include "Style.hpp"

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
			
			template <typename T>
			static StyleSelector GetTypeSelector();
			
			StyleSelector() = default;
			
			bool operator ==(const StyleSelector &rhs) const;
			bool operator !=(const StyleSelector &rhs) const;
			
			// TODO: Replace with operator <=>
			int compare(const StyleSelector &rhs) const;
			
			bool operator <(const StyleSelector &rhs) const;
			
			StyleSelector operator &(const StyleSelector &rhs) const&;
			StyleSelector operator &(StyleSelector &&rhs) &&;
			
			size_t hash_code() const;
			
			StyleSelector GetAsContainerSelector() const;
			bool Selects(const Widgets::Widget *widget) const;
		private:
			static std::unordered_map<std::type_index, bool (*)(const Widgets::Widget *)> sIsFunctions;
			
			Utils::value_ptr<StyleSelector> mContainerSelector;
			std::unordered_set<std::type_index> mTypes;
			
			StyleSelector(std::type_index type);
	};
	
	inline StyleSelector StyleSelector::GetUniversalSelector()
	{
		return StyleSelector();
	}
	
	template <typename T>
	inline StyleSelector StyleSelector::GetTypeSelector()
	{
		std::type_index type = typeid(T);
		
		if (sIsFunctions.count(type) <= 0)
			sIsFunctions.emplace(type, [](const Widgets::Widget *w) { return dynamic_cast<const T *>(w); });
		
		return StyleSelector(type);
	}
	
	inline bool StyleSelector::operator ==(const StyleSelector &rhs) const
	{
		return
			(mContainerSelector == rhs.mContainerSelector) and
			std::equal(mTypes.begin(), mTypes.end(), rhs.mTypes.begin(), rhs.mTypes.end());
	}
	
	inline bool StyleSelector::operator !=(const StyleSelector &rhs) const
	{
		return !(*this == rhs);
	}
	
	inline int StyleSelector::compare(const StyleSelector &rhs) const
	{
		int typesOrdering;
		
		// TODO: Use mTypes.size() <=> rhs.mTypes.size()
		if (mTypes.size() == rhs.mTypes.size())
		{
			if (std::lexicographical_compare(mTypes.begin(), mTypes.end(), rhs.mTypes.begin(), rhs.mTypes.end()))
				typesOrdering = -1;
			else if (std::lexicographical_compare(rhs.mTypes.begin(), rhs.mTypes.end(), mTypes.begin(), mTypes.end()))
				typesOrdering = 1;
			else
				typesOrdering = 0;
		}
		else if (mTypes.size() < rhs.mTypes.size())
			typesOrdering = -1;
		else
			typesOrdering = 1;
		
		if (typesOrdering != 0)
			return typesOrdering;
		else
		{
			const auto containerSelectorOrdering = 
				mContainerSelector ?
					(rhs.mContainerSelector ? mContainerSelector->compare(*rhs.mContainerSelector) : 1) :
					(rhs.mContainerSelector ? -1 : 0);
			
			return containerSelectorOrdering;
		}
	}
	
	inline bool StyleSelector::operator <(const StyleSelector &rhs) const
	{
		return compare(rhs) < 0;
	}
	
	inline size_t StyleSelector::hash_code() const
	{
		return Utils::combined_hash(mContainerSelector, Utils::wrap_collection_to_hash(mTypes));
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
