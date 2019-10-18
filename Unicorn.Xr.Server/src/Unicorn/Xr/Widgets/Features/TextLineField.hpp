#ifndef Unicorn_Xr_Widgets_Features_TextLineField_hpp
#define Unicorn_Xr_Widgets_Features_TextLineField_hpp

#include "TextField.hpp"

namespace Unicorn::Xr::Widgets::Features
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
