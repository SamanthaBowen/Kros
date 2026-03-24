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

#ifndef Kros_XrUi_TextSelection_hpp
#define Kros_XrUi_TextSelection_hpp

#include <memory>
#include <deque>
#include <boost/signals2/connection.hpp>
#include <Kros/Utils/Text/any_text.hpp>

#include "UiElement.hpp"

namespace Kros::XrUi
{
	class TextCaret;
	class TextSelectionSpan;

	namespace Widgets::Features
	{
		class TextFeatureBase;
	}

	class TextSelection :
		public UiElement
	{
		friend TextCaret;
		friend Widgets::Features::TextFeatureBase;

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
