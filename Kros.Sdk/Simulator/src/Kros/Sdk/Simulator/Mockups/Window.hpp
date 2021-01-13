#ifndef Unicorn_Sdk_Simulator_Mockups_Window_hpp
#define Unicorn_Sdk_Simulator_Mockups_Window_hpp

#include <Unicorn/Aux/Graphics/Colors/Color.hpp>

#include <Unicorn/Xr/Widgets/Section.hpp>
#include <Unicorn/Xr/Widgets/Containers/LinearContainer.hpp>

namespace Unicorn::Sdk::Simulator::Mockups
{
	//! \brief A Widget that serves a similar role as the traditional desktop's window.
	class Window :
		public Xr::Widgets::Containers::LinearContainer
	{
		public:
			Window();
			Window(Utils::Text::utf8 name, Aux::Graphics::Colors::Color accentColor, std::unique_ptr<Widget> innerWidget);
		protected:
			Xr::Widgets::Section *GetTitleSection();

			void SetAccentColor(Aux::Graphics::Colors::Color accentColor);
			void SetInnerWidget(Widget *innerWidget);
			void SetInnerWidget(std::unique_ptr<Widget> innerWidget);
		private:
			std::unique_ptr<Xr::Widgets::Section> mTitleSection;
			Xr::Widgets::Widget *mInnerWidget;
	};
}

#endif
