#ifndef Unicorn_Xr_Widgets_TextCaret_hpp
#define Unicorn_Xr_Widgets_TextCaret_hpp

#include <memory>
#include "Unicorn/Xr/Flow/ContentDirection.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Widgets
{
	class TextSelection;

	class TextCaret
	{
		public:
			void Move(ContentDirection direction, Utils::Text::segment_type unit);
			void Delete(ContentDirection direction, Utils::Text::segment_type unit);
			void Insert(const any_text &text);

			std::shared_ptr<TextSelection> GetAttachedSelection() const;
			void StartAttachedSelection();
			void StopAttachedSelection();
		private:
			Utils::Text::any_character_iterator mPosition;
			std::shared_ptr<TextSelection> mSelection;
	};
}
}
}

#include "TextSelection.hpp"

#endif
