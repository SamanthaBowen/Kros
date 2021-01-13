#ifndef Kros_Sdk_Simulator_Mockups_Window_hpp
#define Kros_Sdk_Simulator_Mockups_Window_hpp

#include <Kros/Aux/Graphics/Colors/Color.hpp>

#include <Kros/XrUi/Widgets/Section.hpp>
#include <Kros/XrUi/Widgets/Containers/LinearContainer.hpp>

namespace Kros::Sdk::Simulator::Mockups
{
	//! \brief A Widget that serves a similar role as the traditional desktop's window.
	class Window :
		public XrUi::Widgets::Containers::LinearContainer
	{
		public:
			Window();
			Window(Utils::Text::utf8 name, Aux::Graphics::Colors::Color accentColor, std::unique_ptr<Widget> innerWidget);
		protected:
			XrUi::Widgets::Section *GetTitleSection();

			void SetAccentColor(Aux::Graphics::Colors::Color accentColor);
			void SetInnerWidget(Widget *innerWidget);
			void SetInnerWidget(std::unique_ptr<Widget> innerWidget);
		private:
			std::unique_ptr<XrUi::Widgets::Section> mTitleSection;
			XrUi::Widgets::Widget *mInnerWidget;
	};
}

#endif
