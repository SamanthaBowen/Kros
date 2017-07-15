#ifndef Unicorn_Xr_Widgets_Features_TextFeature_hpp
#define Unicorn_Xr_Widgets_Features_TextFeature_hpp

#include <memory>
#include <unordered_set>
#include <boost/qvm/vec.hpp>

#include "detail/SourceTextIterator.hpp"
#include "Unicorn/Utils/Text/any_text_iterator.hpp"
#include "Unicorn/Utils/Text/is_mutable_text.hpp"

#include "Feature.hpp"
#include "TextFeatureBase.hpp"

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
		template <typename Text>
		class TextFeature :
			public Feature<Text>, public TextFeatureBase
		{
			public:
				template <typename Source>
				TextFeature(const Utils::Text::utf8 &name, Source &&source) :
					Feature<Text>(name, source)
				{
				}

				virtual bool GetTouchTargetable() const override
				{
					return true;
				}

				virtual void AddCaret(const std::shared_ptr<TextCaret> &caret) override
				{
					mCarets.insert(Feature<Text>::AddChild(caret));
				}

				virtual void RemoveCaret(const std::shared_ptr<TextCaret> &caret) override
				{
					Feature<Text>::RemoveChild(caret);
					mCarets.erase(caret);
				}

				virtual Utils::Text::any_text Substring(const Utils::Text::any_text_iterator &begin, const Utils::Text::any_text_iterator &end) const override
				{
					// HACK: If this works, it's only because substr isn't picky about which string the iterator points to.
					//       As long as the strings are the same value.

					return
						Feature<Text>::GetValue().substr
						(
							typename Text::text_iterator(begin.any_cast<detail::SourceTextIterator<Text>>()),
							typename Text::text_iterator(end.any_cast<detail::SourceTextIterator<Text>>())
						);
				}

				virtual void Insert(const Utils::Text::any_text_iterator &itr, const Utils::Text::any_text &text) override final
				{
					if (IsWritable())
					{
						Text value = Feature<Text>::GetValue();

						// HACK: If this works, it's only because insert isn't picky about which string the iterator points to.
						//       As long as the strings are the same value.

						value.insert(typename Text::text_iterator(itr.any_cast<detail::SourceTextIterator<Text>>()), text);

						if (!Utils::Text::is_mutable_text_v<const Text>)
							Feature<Text>::SetValue(value);

						for (auto &&caret : mCarets)
						{
							if (itr <= caret->GetTextPosition())
								caret->Offset(Utils::Text::segment_type::Character, text.length(Utils::Text::segment_type::Character));
						}

						HandleInsert(itr, text);
					}
				}

				virtual void Delete(Utils::Text::any_text_iterator begin, Utils::Text::any_text_iterator end) override final
				{
					if (IsWritable())
					{
						Text value = Feature<Text>::GetValue();

						// HACK: If this works, it's only because erase isn't picky about which string the iterator points to.
						//       As long as the strings are the same value.

						for (auto &&caret : mCarets)
						{
							auto caretTextPosition = caret->GetTextPosition();

							if (end <= caretTextPosition)
								caret->Offset(Utils::Text::segment_type::Character, begin.get_character_index() - end.get_character_index());
							else if (begin <= caretTextPosition)
								caret->MoveTo(begin);
						}

						value.erase
						(
							typename Text::text_iterator(begin.any_cast<detail::SourceTextIterator<Text>>()),
							typename Text::text_iterator(end.any_cast<detail::SourceTextIterator<Text>>())
						);

						if (!Utils::Text::is_mutable_text_v<const Text>)
							Feature<Text>::SetValue(value);

						HandleDelete(begin, end);

						// TODO: Move to appropriate implementations of HandleDelete?
						UpdateCarets();
					}
				}
			protected:
				virtual void HandleTouchStarted(const std::shared_ptr<Gestures::Touch> &touch) override
				{
					touch->GetViewer()->ConsiderCaret
					(
						std::static_pointer_cast<TextFeature>(Widget::shared_from_this()),
						touch->GetSphere().Center - Feature<Text>::GetPosition()
					);
				}

				virtual void HandleInsert(const Utils::Text::any_text_iterator &itr, const Utils::Text::any_text &text) {}
				virtual void HandleDelete(const Utils::Text::any_text_iterator &begin, const Utils::Text::any_text_iterator &end) {}
			private:
				virtual void HandleValueChanged(boost::optional<const T &> oldValue, boost::optional<const T &> newValue) override
				{
					FixCaretsFromValueChange
					(
						oldValue ? oldValue->length(Utils::Text::segment_type::Character) : std::string::npos,
						newValue ? newValue->length(Utils::Text::segment_type::Character) : 0
					);
				}

				virtual boost::signals2::connection AddValueChangedHandler
				(
					const std::function
					<
						void (boost::optional<Utils::Text::any_text> oldValue, boost::optional<Utils::Text::any_text> newValue)
					> &func
				) override
				{
					return
						Feature<Text>::AddValueChangedHandler
						(
							[func](auto &&o, auto &&n)
							{
								func
								(
									o ? boost::optional<Utils::Text::any_text>(*o) : boost::none,
									n ? boost::optional<Utils::Text::any_text>(*n) : boost::none
								);
							}
						);
				}

				virtual void AddSelection(const std::shared_ptr<TextSelection> &selection) override
				{
					Feature<Text>::AddChild(selection);
				}

				virtual void RemoveSelection(const std::shared_ptr<TextSelection> &selection) override
				{
					Feature<Text>::RemoveChild(selection);
				}

				virtual Utils::Text::any_text_iterator Begin() override
				{
					return detail::SourceTextIterator<Text>::begin(Feature<Text>::GetWrapperSource());
				}

				virtual Utils::Text::any_text_iterator End() override
				{
					// TODO: text_iterator should have a offset(segment_type::Document, +-1).

					return detail::SourceTextIterator<Text>::end(Feature<Text>::GetWrapperSource());
				}

				bool IsWritable() const
				{
					return
						Utils::Text::is_mutable_text_v<const Text> ||
						Feature<Text>::GetSource()->CanSetValue();
				}
		};
	}
}
}
}

#include "Unicorn/Xr/Widgets/TextCaret.hpp"

#endif
