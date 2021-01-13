#ifndef Unicorn_Sdk_Simulator_Mockups_MinimalWindow_hpp
#define Unicorn_Sdk_Simulator_Mockups_MinimalWindow_hpp

#include <Unicorn/Xr/Widgets/Features/Label.hpp>
#include "Window.hpp"

namespace Unicorn::Sdk::Simulator::Mockups
{
	//! \brief A minimal Window class for easy implementation of windows.
	class MinimalWindow :
		public Window
	{
		public:
			MinimalWindow();
			MinimalWindow(Utils::Text::utf8 title, Aux::Graphics::Colors::Color accentColor);
			MinimalWindow(Utils::Text::utf8 title, Aux::Graphics::Colors::Color accentColor, std::unique_ptr<Widget> innerWidget);

			Utils::Text::utf8 GetTitle() const;
			void SetTitle(Utils::Text::utf8 title);
			bool GetTitleIsVisible();
			void SetTitleIsVisible(bool titleIsVisible);

			using Window::SetAccentColor;
			using Window::SetInnerWidget;
		private:
			std::unique_ptr<Xr::Widgets::Features::Label> mTitleLabel;

			Utils::Text::utf8 mTitle;
			bool mTitleIsVisible;

			void MakeTitleVisible();
			void MakeTitleInvisible();
	};
}

#endif
