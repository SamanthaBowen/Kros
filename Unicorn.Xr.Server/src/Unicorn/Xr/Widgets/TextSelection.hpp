#ifndef Unicorn_Xr_Widgets_TextSelection_hpp
#define Unicorn_Xr_Widgets_TextSelection_hpp

#include <memory>
#include "Unicorn/Xr/Flow/ContentDirection.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Widgets
{
	class TextCaret;

	class TextSelection
	{
		public:
			any_text GetSelected() const;
			void DeleteSelected();
			std::array<std::shared_ptr<TextCaret>, 2> GetAttachedCarets();
		private:
			std::shared_ptr<TextCaret> mCaret0;
			std::shared_ptr<TextCaret> mCaret1;
	};
}
}
}

#include "TextCaret.hpp"

#endif
