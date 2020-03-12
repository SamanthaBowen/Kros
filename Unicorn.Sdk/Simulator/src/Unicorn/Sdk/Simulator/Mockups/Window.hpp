#ifndef Unicorn_Sdk_Simulator_Mockups_Window_hpp
#define Unicorn_Sdk_Simulator_Mockups_Window_hpp

#include <Unicorn/Aux/Graphics/Colors/Color.hpp>

#include <Unicorn/Xr/Widgets/Section.hpp>
#include <Unicorn/Xr/Widgets/Features/Label.hpp>
#include <Unicorn/Xr/Widgets/Containers/LinearContainer.hpp>

namespace Unicorn::Sdk::Simulator::Mockups
{
	class Window :
		public Xr::Widgets::Containers::LinearContainer
	{
		public:
			Window();
			Window(Utils::Text::utf8 title, Aux::Graphics::Colors::Color accentColor, std::unique_ptr<Widget> innerWidget);

			Utils::Text::utf8 GetTitle() const;
			void SetTitle(Utils::Text::utf8);

			Aux::Graphics::Colors::Color GetAccentColor() const;
			void SetAccentColor(Aux::Graphics::Colors::Color accentColor);

			void SetInnerWidget(std::unique_ptr<Widget> innerWidget);
		private:
			std::unique_ptr<Xr::Widgets::Section> mTitleSection;
			Xr::Widgets::Features::Label *mTitleLabel;
			std::unique_ptr<Xr::Widgets::Widget> mInnerWidget;
	};
}

#endif
