#ifndef Unicorn_Xr_Styling_StylePsuedoTag_hpp
#define Unicorn_Xr_Styling_StylePsuedoTag_hpp

#include "Style.hpp"
#include "Stylesheet.hpp"

namespace Unicorn::Xr::Widgets
{
	class Widget;
}

namespace Unicorn::Xr::Styling
{
	enum class StylePsuedoTag
	{
		UserArrangeable,
	};
	
	class StylePsuedoTagSwitch
	{
		friend Widgets::Widget;
		
		public:
			StylePsuedoTagSwitch() = delete;
			StylePsuedoTagSwitch(const StylePsuedoTagSwitch &) = delete;
			~StylePsuedoTagSwitch();
			
			bool Get() const;
			void Set(bool on);
		private:
			Widgets::Widget *mWidget;
			StylePsuedoTag mTag;
			
			StylePsuedoTagSwitch(Widgets::Widget *widget, StylePsuedoTag tag);
	};
}

#endif
