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
	class TextLineField :
		public TextField
	{
		public:
			TextLineField();
			TextLineField(const Utils::Text::utf8 &name);
			TextLineField(const Utils::Text::utf8 &name, const std::shared_ptr<Source<Utils::Text::utf8>> &source);

			template <typename U>
			TextLineField(const Utils::Text::utf8 &name, const std::shared_ptr<Source<U>> &source) :
				TextLineField(name, std::make_shared<Sources::AdapterSource<Utils::Text::utf8>>(source))
			{
			}

			TextLineField(const Utils::Text::utf8 &name, const Utils::Text::utf8 &value);
	};
}
}
}
}

#endif
