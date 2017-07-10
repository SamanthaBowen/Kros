#ifndef Unicorn_Xr_Widgets_TextCaret_hpp
#define Unicorn_Xr_Widgets_TextCaret_hpp

#include <memory>

#include "Widget.hpp"
#include "Unicorn/Xr/Viewers/Viewer.hpp"
#include "Unicorn/Xr/Flow/ContentDirection.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Widgets
{
	class TextSelection;

	namespace detail
	{
		class TextEditing;
	}

	class TextCaret :
		public Widget
	{
		friend class detail::TextEditing;

		public:
			enum class Unit
			{
				Character = 1,	// Left/Right,   Up/Down
				Page = 2,		//    ?/?    , PgUp/PgDown
				Document = 3,   // Home/End  ,    ?/?
			};

			std::shared_ptr<Viewers::Viewer> GetViewer() const;

			void Move(Flow::ContentDirection direction, Unit unit);
			void Delete(Flow::ContentDirection direction, Unit unit);
			void Insert(const any_text &text);

			std::shared_ptr<TextSelection> GetAttachedSelection() const;
			void StartAttachedSelection();
			void StopAttachedSelection();
		private:
			detail::TextEditing mText;
			std::shared_ptr<Viewers::Viewer> mViewer;
			Utils::Text::any_character_iterator mPosition;
			std::shared_ptr<TextSelection> mSelection;
	};
}
}
}

#include "TextSelection.hpp"

#endif
