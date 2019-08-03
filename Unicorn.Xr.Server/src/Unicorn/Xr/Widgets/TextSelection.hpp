#ifndef Unicorn_Xr_Widgets_TextSelection_hpp
#define Unicorn_Xr_Widgets_TextSelection_hpp

#include <memory>
#include <deque>
#include <boost/signals2/connection.hpp>

#include <Unicorn/Utils/Text/any_text.hpp>

#include "Unicorn/Xr/Flow/ContentDirection.hpp"
#include "Unicorn/Xr/Widgets/Widget.hpp"

namespace Unicorn::Xr::Widgets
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
			TextSelection(TextCaret *caret0, TextCaret *caret1);

			Utils::Text::any_text GetSelected() const;
			void DeleteSelected();
			std::array<TextCaret*, 2> GetAttachedCarets();
			TextCaret *GetOppositeCaret(TextCaret *other);
			const TextCaret *GetOppositeCaret(const TextCaret *other) const;
		private:
			boost::signals2::scoped_connection mCaret0Moved;
			boost::signals2::scoped_connection mCaret1Moved;

			TextCaret *mCaret0;
			TextCaret *mCaret1;
			bool mSelectedAll;

			std::deque<std::unique_ptr<TextSelectionSpan>> mSpans;
			ssize_t mLineDifference;

			void UpdateSpan0(TextSelectionSpan *span, ssize_t newLineDifference);
			void UpdateSpan1(TextSelectionSpan *span, ssize_t newLineDifference);

			void SetSpan
			(
				TextSelectionSpan *span,
				const Utils::Text::any_text_iterator &iter0,
				const Utils::Text::any_text_iterator &iter1
			);
	};
}

#include "TextCaret.hpp"
#include "TextSelectionSpan.hpp"

#endif
