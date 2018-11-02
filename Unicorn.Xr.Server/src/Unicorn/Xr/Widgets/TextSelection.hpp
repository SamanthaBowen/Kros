#ifndef Unicorn_Xr_Widgets_TextSelection_hpp
#define Unicorn_Xr_Widgets_TextSelection_hpp

#include <memory>
#include <deque>
#include <boost/signals2/connection.hpp>

#include <Unicorn/Utils/Text/any_text.hpp>

#include "Unicorn/Xr/Flow/ContentDirection.hpp"
#include "Unicorn/Xr/Widgets/Widget.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Widgets
{
	class TextCaret;
	class TextSelectionSpan;

	namespace Features
	{
		class TextFeatureBase;
	}

	class TextSelection :
		public Widget
	{
		friend class TextCaret;
		friend class Features::TextFeatureBase;

		public:
			TextSelection(const std::shared_ptr<TextCaret> &caret0, const std::shared_ptr<TextCaret> &caret1);

			Utils::Text::any_text GetSelected() const;
			void DeleteSelected();
			std::array<std::shared_ptr<TextCaret>, 2> GetAttachedCarets();
			std::shared_ptr<TextCaret> GetOppositeCaret(const std::shared_ptr<TextCaret> &other);
		private:
			boost::signals2::scoped_connection mCaret0Moved;
			boost::signals2::scoped_connection mCaret1Moved;

			std::shared_ptr<TextCaret> mCaret0;
			std::shared_ptr<TextCaret> mCaret1;
			bool mSelectedAll;

			std::deque<std::unique_ptr<TextSelectionSpan>> mSpans;
			ssize_t mLineDifference;

			void UpdateSpan0(const std::shared_ptr<TextSelectionSpan> &span, ssize_t newLineDifference);
			void UpdateSpan1(const std::shared_ptr<TextSelectionSpan> &span, ssize_t newLineDifference);

			void SetSpan
			(
				const std::shared_ptr<TextSelectionSpan> &span,
				const Utils::Text::any_text_iterator &iter0,
				const Utils::Text::any_text_iterator &iter1
			);
	};
}
}
}

#include "TextCaret.hpp"

#endif
