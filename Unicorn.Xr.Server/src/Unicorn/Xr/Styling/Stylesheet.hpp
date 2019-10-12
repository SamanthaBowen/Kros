#ifndef Unicorn_Xr_Styling_Stylesheet_hpp
#define Unicorn_Xr_Styling_Stylesheet_hpp

#include <typeindex>
#include <map>
#include <unordered_set>
#include <unordered_map>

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
			
			bool operator <(const StyleSelector &rhs) const;
			
			size_t hash_code() const;
			
			bool Selects(const Widgets::Widget *widget) const;
		private:
			static std::unordered_map<std::type_index, bool (*)(const Widgets::Widget *)> sIsFunctions;
			
			std::optional<std::type_index> mType;
			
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
		return (mType == rhs.mType);
	}
	
	inline bool StyleSelector::operator !=(const StyleSelector &rhs) const
	{
		return (mType != rhs.mType);
	}
	
	inline bool StyleSelector::operator <(const StyleSelector &rhs) const
	{
		if (!mType.has_value())
			return rhs.mType.has_value();
		else if (!rhs.mType.has_value())
			return false;
		else
			return *mType < *rhs.mType;
	}
	
	inline size_t StyleSelector::hash_code() const
	{
		return Utils::combined_hash(mType);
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
			
			Stylesheet();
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
