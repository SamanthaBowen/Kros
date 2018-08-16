#ifndef Unicorn_Xr_Widgets_Features_TextFeatureBase_hpp
#define Unicorn_Xr_Widgets_Features_TextFeatureBase_hpp

#include <functional>
#include <memory>
#include <unordered_set>
#include <boost/qvm/vec.hpp>

#include <Unicorn/Utils/Text/any_text_iterator.hpp>

#include "Feature.hpp"
#include "Unicorn/Xr/Flow/ContentFlow.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Widgets
{
	class TextCaret;
	class TextSelection;

	namespace Features
	{
		class TextFeatureBase
		{
			friend class Widgets::TextCaret;
			friend class Widgets::TextSelection;

			template <typename Text>
			friend class TextFeature;

			public:
				virtual ~TextFeatureBase() = default;

				virtual Utils::Text::any_text_iterator GetCaretTextPosition(const boost::qvm::vec<Geometry::Length, 3> &spacePosition) = 0;
				virtual boost::qvm::vec<Geometry::Length, 3> GetCaretSpacePosition(const Utils::Text::any_text_iterator &textPosition) const = 0;

				// TODO: Document that this is horizontal text height and vertical text width.
				virtual Geometry::Length GetFontSize(const Utils::Text::any_text_iterator &textPosition) const = 0;

				virtual Flow::ContentFlow GetTextDirectionAt(const Utils::Text::any_text_iterator &textPosition) const = 0;

				virtual Utils::Text::any_text Substring(const Utils::Text::any_text_iterator &begin, const Utils::Text::any_text_iterator &end) const = 0;
				virtual void Insert(const Utils::Text::any_text_iterator &itr, const Utils::Text::any_text &text) = 0;
				virtual void Delete(Utils::Text::any_text_iterator begin, Utils::Text::any_text_iterator end) = 0;
			protected:
				void UpdateCarets();
				void FixCaretsFromValueChange(size_t oldCharLength, size_t newCharLength);

				virtual void MoveCaret(const std::shared_ptr<TextCaret> &caret, Flow::ContentDirection direction, Input::TextUnit unit) = 0;
			private:
				std::unordered_set<std::shared_ptr<TextCaret>> mCarets;

				virtual void AddCaret(const std::shared_ptr<TextCaret> &caret) = 0;
				virtual void RemoveCaret(const std::shared_ptr<TextCaret> &caret) = 0;
				virtual void AddSelection(const std::shared_ptr<TextSelection> &selection) = 0;
				virtual void RemoveSelection(const std::shared_ptr<TextSelection> &selection) = 0;

				virtual Utils::Text::any_text_iterator Begin() = 0;
				virtual Utils::Text::any_text_iterator End() = 0;
		};
	}
}
}
}

#endif
