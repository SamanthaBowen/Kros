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

#ifndef Kros_XrUi_Widgets_Features_TextLineField_hpp
#define Kros_XrUi_Widgets_Features_TextLineField_hpp

#include "TextField.hpp"

namespace Kros::XrUi::Widgets::Features
{
	/*!
		\brief A text box that binds to line of text that can write to the text if permitted.

		A text box that binds to line of text that can write to the text if permitted. Technically it can bind to text with
		line breaks, but it will be displayed weirdly.
	*/
	class TextLineField :
		public TextField
	{
		public:
			TextLineField();
			TextLineField(const Utils::Text::utf8 &name);
			TextLineField(const Utils::Text::utf8 &name, const Utils::Text::utf8 &value);
			TextLineField(const Utils::Text::utf8 &name, const std::shared_ptr<Sources::Source<Utils::Text::utf8>> &source);

			template <typename U>
			TextLineField(const Utils::Text::utf8 &name, const std::shared_ptr<Sources::Source<U>> &source) :
				TextLineField(name, std::make_shared<Sources::AdapterSource<Utils::Text::utf8>>(source))
			{
			}

			virtual Utils::Text::any_text_iterator GetOffsetTextPosition
			(
				const Utils::Text::any_text_iterator &textPosition,
				Layout::Direction direction, Input::TextUnit unit
			) override;
		protected:
			virtual void HandleEffectiveStyleChanged(const Styling::Style &oldStyle, const Styling::Style &newStyle) override;
			
			// HACK: Overriding this this a hack. TextLineField is subsitute TextField's UpdateSizeSpecs function with its own.
			virtual void HandlePreferredSizeChanged(const Geometry::Size &oldPreferredSize, const Geometry::Size &newPreferredSize) override;
	};
}

#endif
