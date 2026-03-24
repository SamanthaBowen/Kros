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

#ifndef Kros_XrUi_Widgets_Features_TextFeatureBase_hpp
#define Kros_XrUi_Widgets_Features_TextFeatureBase_hpp

#include <functional>
#include <memory>
#include <unordered_set>
#include <boost/qvm/vec.hpp>

#include <Kros/Utils/Text/any_text_iterator.hpp>

#include "Feature.hpp"
#include "Kros/XrUi/Layout/Flow.hpp"

namespace Kros::XrUi
{
	class TextCaret;
	class TextSelection;
}

namespace Kros::XrUi::Widgets::Features
{
	//! \brief Base class of all Features that bind to text.
	class TextFeatureBase
	{
		friend TextCaret;
		friend TextSelection;

		template <typename Text>
		friend class TextFeature;

		public:
			virtual ~TextFeatureBase();

			virtual Utils::Text::any_text_iterator GetBeginTextPosition() = 0;
			virtual Utils::Text::any_text_iterator GetEndTextPosition() = 0;
			virtual Utils::Text::any_text_iterator GetCaretTextPosition(boost::qvm::vec<Geometry::Length, 3> spacePosition) = 0;
			virtual boost::qvm::vec<Geometry::Length, 3> GetCaretSpacePosition(const Utils::Text::any_text_iterator &textPosition) const = 0;

			virtual Utils::Text::any_text_iterator GetOffsetTextPosition
			(
				const Utils::Text::any_text_iterator &textPosition,
				Layout::Direction direction, Input::TextUnit unit
			) = 0;

			// TODO: Document that this is horizontal text height and vertical text width.
			virtual Geometry::Length GetFontSize(const Utils::Text::any_text_iterator &textPosition) const = 0;

			virtual Layout::Flow GetTextDirectionAt(const Utils::Text::any_text_iterator &textPosition) const = 0;

			virtual Utils::Text::any_text Substring(const Utils::Text::any_text_iterator &begin, const Utils::Text::any_text_iterator &end) const = 0;
			virtual void Insert(const Utils::Text::any_text_iterator &itr, const Utils::Text::any_text &text) = 0;
			virtual void Delete(Utils::Text::any_text_iterator begin, Utils::Text::any_text_iterator end) = 0;
		protected:
			void UpdateCarets();
			void FixCaretsFromValueChange(size_t oldCharLength, size_t newCharLength);
		private:
			std::unordered_set<TextCaret*> mCarets;

			virtual void AddCaret(TextCaret *caret) = 0;
			virtual void RemoveCaret(TextCaret *caret);
			virtual void AddSelection(TextSelection *selection) = 0;
			virtual void RemoveSelection(TextSelection *selection);
	};
}

#endif
