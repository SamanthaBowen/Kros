#ifndef Unicorn_Xr_Styling_Stylesheet_hpp
#define Unicorn_Xr_Styling_Stylesheet_hpp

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
			static StyleSelector GetUniversal();
			
			size_t hash_code() const;
	};
	
	class Stylesheet
	{
		public:
			Stylesheet();
			
			bool GetIsFullySpecified() const;
			StyleBlock Cascade(const Widgets::Widget *widget) const;
		private:
			StyleBlock mUniversal;
			
			StyleBlock CascadeImpl(const Widgets::Widget *widget, const Widgets::Widget *cascadeIterator);
	};
	
	inline size_t StyleSelector::hash_code() const
	{
		return Utils::combined_hash();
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

#endif
