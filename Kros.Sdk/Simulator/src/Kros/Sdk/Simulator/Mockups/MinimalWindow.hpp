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

#ifndef Kros_Sdk_Simulator_Mockups_MinimalWindow_hpp
#define Kros_Sdk_Simulator_Mockups_MinimalWindow_hpp

#include <Kros/XrUi/Widgets/Features/Label.hpp>
#include "Window.hpp"

namespace Kros::Sdk::Simulator::Mockups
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
			std::unique_ptr<XrUi::Widgets::Features::Label> mTitleLabel;

			Utils::Text::utf8 mTitle;
			bool mTitleIsVisible;

			void MakeTitleVisible();
			void MakeTitleInvisible();
	};
}

#endif
