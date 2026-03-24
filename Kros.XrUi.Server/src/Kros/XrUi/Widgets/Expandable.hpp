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

#ifndef Kros_XrUi_Widgets_Features_Expandable_hpp
#define Kros_XrUi_Widgets_Features_Expandable_hpp

#include "WrapperWidget.hpp"
#include "Containers/LinearContainer.hpp"
#include "Features/ToggleButton.hpp"

namespace Kros::XrUi::Widgets
{
	//! \brief A widget that shows a small preview widget, but can be expanded.
	class Expandable :
		public WrapperWidget<Containers::LinearContainer>
	{
		public:
			// TODO: Use unique_ptr?
			using WidgetFactory = std::shared_ptr<Widget>();

			Expandable
			(
				Utils::Text::utf8 name,
				std::function<WidgetFactory> previewFactory,
				std::function<WidgetFactory> expandedFactory
			);

			virtual ~Expandable() = default;
		private:
			Sources::WrapperSource<bool> mExpandedSource;

			std::shared_ptr<Features::ToggleButton> mExpandButton;
			std::shared_ptr<Widget> mExpanded;
			std::function<WidgetFactory> mPreviewFactory;
			std::function<WidgetFactory> mExpandedFactory;

			void HandleExpandedChanged(bool oldValue, bool newValue);
	};
}

#endif
