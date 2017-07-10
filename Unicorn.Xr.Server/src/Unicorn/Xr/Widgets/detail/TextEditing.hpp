#ifndef Unicorn_Xr_Widgets_detail_TextEditing_hpp
#define Unicorn_Xr_Widgets_detail_TextEditing_hpp

#include <memory>
#include <unordered_set>

namespace Unicorn
{
namespace Xr
{
namespace Widgets
{
	class TextCaret;
	class TextSelection;

	namespace detail
	{
		class TextEditing
		{
			public:
				std::shared_ptr<TextCaret> CreateCaret(const any_text_iterator &itr);

				void Insert(const any_text_iterator &itr, const any_text &text);
				void Delete(const any_text_iterator &begin, const any_text_iterator &end);
			private:
				std::unordered_set<TextCaret> mCarets;
		};
	}
}
}
}

#include "Unicorn/Xr/Widgets/TextCaret.hpp"

#endif
