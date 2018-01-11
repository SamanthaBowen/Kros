#ifndef Unicorn_Xr_Widgets_Features_TextLineField_hpp
#define Unicorn_Xr_Widgets_Features_TextLineField_hpp

#include "TextField.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Widgets
{
namespace Features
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
			TextLineField(const Utils::Text::utf8 &name, const std::shared_ptr<Sources::Source<Utils::Text::utf8>> &source);

			template <typename U>
			TextLineField(const Utils::Text::utf8 &name, const std::shared_ptr<Sources::Source<U>> &source) :
				TextLineField(name, std::make_shared<Sources::AdapterSource<Utils::Text::utf8>>(source))
			{
			}

			TextLineField(const Utils::Text::utf8 &name, const Utils::Text::utf8 &value);
		protected:
			virtual void MoveCaret(const std::shared_ptr<TextCaret> &caret, Flow::ContentDirection direction, TextCaret::Unit unit) override;

			virtual void HandleFlowChanged(const Flow::ContentFlow &oldFlow, const Flow::ContentFlow &newFlow) override;
			virtual void HandlePreferredSizeChanged(const boost::qvm::vec<double, 3> &oldPreferredSize, const boost::qvm::vec<double, 3> &newPreferredSize) override;
	};
}
}
}
}

#endif
