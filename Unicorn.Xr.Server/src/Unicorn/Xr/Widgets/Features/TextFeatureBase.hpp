#ifndef Unicorn_Xr_Widgets_Features_TextFeatureBase_hpp
#define Unicorn_Xr_Widgets_Features_TextFeatureBase_hpp

#include <functional>
#include <memory>
#include <unordered_set>
#include <boost/qvm/vec.hpp>

#include <Unicorn/Utils/Text/any_text_iterator.hpp>

#include "Feature.hpp"
#include "Unicorn/Xr/Layout/Flow.hpp"

namespace Unicorn::Xr::Widgets
{
	class TextCaret;
	class TextSelection;

	namespace Features
	{
		//! \brief Base class of all Features that bind to text.
		class TextFeatureBase
		{
			friend class Widgets::TextCaret;
			friend class Widgets::TextSelection;

			template <typename Text>
			friend class TextFeature;

			public:
				virtual ~TextFeatureBase();

				virtual Utils::Text::any_text_iterator GetBeginTextPosition() = 0;
				virtual Utils::Text::any_text_iterator GetEndTextPosition() = 0;
				virtual Utils::Text::any_text_iterator GetCaretTextPosition(const boost::qvm::vec<Geometry::Length, 3> &spacePosition) = 0;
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
}

#endif
