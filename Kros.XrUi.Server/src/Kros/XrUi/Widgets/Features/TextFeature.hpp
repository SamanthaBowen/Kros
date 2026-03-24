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

#ifndef Kros_XrUi_Widgets_Features_TextFeature_hpp
#define Kros_XrUi_Widgets_Features_TextFeature_hpp

#include <memory>
#include <unordered_set>
#include <boost/qvm/vec.hpp>

#include <Kros/Utils/Text/any_text_iterator.hpp>
#include <Kros/Utils/Text/is_mutable_text.hpp>

#include "Feature.hpp"
#include "TextFeatureBase.hpp"
#include "detail/SourceTextIterator.hpp"

namespace Kros::XrUi
{
	class TextCaret;
	class TextSelection;
}

namespace Kros::XrUi::Widgets::Features
{
	//! \brief Base class of Features that bind to given text type.
	template <typename Text>
	class TextFeature :
		public Feature<Text>, public TextFeatureBase
	{
		public:
			template <typename Source>
			TextFeature(const Utils::Text::utf8 &name, Source &&source);

			virtual Utils::Text::any_text_iterator GetBeginTextPosition() override;
			virtual Utils::Text::any_text_iterator GetEndTextPosition() override;

			bool GetSuggestsCaret() const;
			void SetSuggestsCaret(bool suggestsCaret);

			virtual Utils::Text::any_text Substring(const Utils::Text::any_text_iterator &begin, const Utils::Text::any_text_iterator &end) const override;
			virtual void Insert(const Utils::Text::any_text_iterator &itr, const Utils::Text::any_text &text) override final;
			virtual void Delete(Utils::Text::any_text_iterator begin, Utils::Text::any_text_iterator end) override final;
		protected:
			virtual bool IsWritable() const;

			virtual void HandleTouchStarted(const std::shared_ptr<Gestures::Touch> &touch) override;
			virtual void HandleValueChanged(const std::optional<Text> &oldValue, const std::optional<Text> &newValue) override;

			virtual void HandleInsert(const Utils::Text::any_text_iterator &itr, const Utils::Text::any_text &text) {}
			virtual void HandleDelete(const Utils::Text::any_text_iterator &begin, const Utils::Text::any_text_iterator &end) {}
		private:
			struct TouchInfo
			{
				std::shared_ptr<TextCaret> Caret;
				boost::signals2::scoped_connection TouchMovedConnection;
				boost::signals2::scoped_connection TouchUnmadeConnection;

				TouchInfo
				(
					std::shared_ptr<TextCaret> caret,
					boost::signals2::scoped_connection touchMovedConnection,
					boost::signals2::scoped_connection touchUnmadeConnection
				);
			};

			bool mSuggestsCaret;
			bool mTextChangeWarrented;
			std::unordered_map<std::shared_ptr<Gestures::Touch>, TouchInfo> mCaretsByTouch;

			virtual bool GetTouchTargetableImpl() const override;

			virtual void AddCaret(TextCaret *caret) override;
			virtual void RemoveCaret(TextCaret *caret) override;
			virtual void AddSelection(TextSelection *selection) override;
			virtual void RemoveSelection(TextSelection *selection) override;

			void HandleTouchMoved(const std::shared_ptr<Gestures::Touch> &touch);
			void HandleTouchUnmade(const std::shared_ptr<Gestures::Touch> &touch);
	};

	template <typename Text>
	template <typename Source>
	inline TextFeature<Text>::TextFeature(const Utils::Text::utf8 &name, Source &&source) :
		Feature<Text>(name, std::forward<Source>(source)),
		mSuggestsCaret(false),
		mTextChangeWarrented(false)
	{
	}

	template <typename Text>
	inline bool TextFeature<Text>::GetTouchTargetableImpl() const
	{
		return true;
	}

	template <typename Text>
	inline Utils::Text::any_text_iterator TextFeature<Text>::GetBeginTextPosition()
	{
		return detail::SourceTextIterator<Text>::begin(Feature<Text>::GetWrapperSource());
	}

	template <typename Text>
	inline Utils::Text::any_text_iterator TextFeature<Text>::GetEndTextPosition()
	{
		// TODO: text_iterator should have a offset(segment_type::Document, +-1).

		return detail::SourceTextIterator<Text>::end(Feature<Text>::GetWrapperSource());
	}

	template <typename Text>
	inline bool TextFeature<Text>::GetSuggestsCaret() const
	{
		return mSuggestsCaret;
	}

	template <typename Text>
	inline void TextFeature<Text>::SetSuggestsCaret(bool suggestsCaret)
	{
		mSuggestsCaret = suggestsCaret;
	}

	template <typename Text>
	inline Utils::Text::any_text TextFeature<Text>::Substring
	(
		const Utils::Text::any_text_iterator &begin, const Utils::Text::any_text_iterator &end
	) const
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

	template <typename Text>
	inline void TextFeature<Text>::Insert(const Utils::Text::any_text_iterator &itr, const Utils::Text::any_text &text)
	{
		if (IsWritable())
		{
			Text value = Feature<Text>::GetValue();
			Text textToInsert = text;

			// HACK: If this works, it's only because insert isn't picky about which string the iterator points to.
			//       As long as the strings are the same value.

			value.insert(typename Text::text_iterator(itr.any_cast<detail::SourceTextIterator<Text>>()), textToInsert);

			if (!Utils::Text::is_mutable_text_v<const Text>)
			{
				mTextChangeWarrented = true;
				Feature<Text>::SetValue(value);
			}

			for (auto &&caret : mCarets)
			{
				if (itr <= caret->GetTextPosition())
					caret->Offset(Utils::Text::segment_type::CodeUnit, textToInsert.length(Utils::Text::segment_type::CodeUnit));
			}

			HandleInsert(itr, text);
		}
	}

	template <typename Text>
	inline void TextFeature<Text>::Delete(Utils::Text::any_text_iterator begin, Utils::Text::any_text_iterator end)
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
					caret->Offset(Utils::Text::segment_type::CodeUnit, begin.get_codeunit_index() - end.get_codeunit_index());
				else if (begin <= caretTextPosition)
					caret->MoveTo(begin);
			}

			value.erase
			(
				typename Text::text_iterator(begin.any_cast<detail::SourceTextIterator<Text>>()),
				typename Text::text_iterator(end.any_cast<detail::SourceTextIterator<Text>>())
			);

			if (!Utils::Text::is_mutable_text_v<const Text>)
			{
				mTextChangeWarrented = true;
				Feature<Text>::SetValue(value);
			}

			HandleDelete(begin, end);

			// TODO: Move to appropriate implementations of HandleDelete?
			UpdateCarets();
		}
	}

	template <typename Text>
	inline bool TextFeature<Text>::IsWritable() const
	{
		return
			Utils::Text::is_mutable_text_v<const Text> ||
			Feature<Text>::GetSource()->CanSetValue();
	}

	template <typename Text>
	inline void TextFeature<Text>::AddCaret(TextCaret *caret)
	{
		TextFeatureBase::AddCaret(Feature<Text>::AddChild(caret));
	}

	template <typename Text>
	inline void TextFeature<Text>::RemoveCaret(TextCaret *caret)
	{
		Feature<Text>::RemoveChild(caret);
		TextFeatureBase::RemoveCaret(caret);
	}

	template <typename Text>
	inline void TextFeature<Text>::AddSelection(TextSelection *selection)
	{
		Feature<Text>::AddChild(selection);
		TextFeatureBase::AddSelection(selection);
	}

	template <typename Text>
	inline void TextFeature<Text>::RemoveSelection(TextSelection *selection)
	{
		Feature<Text>::RemoveChild(selection);
		TextFeatureBase::RemoveSelection(selection);
	}

	template <typename Text>
	inline TextFeature<Text>::TouchInfo::TouchInfo
	(
		std::shared_ptr<TextCaret> caret,
		boost::signals2::scoped_connection touchMovedConnection,
		boost::signals2::scoped_connection touchUnmadeConnection
	) :
		Caret(std::move(caret)),
		TouchMovedConnection(std::move(touchMovedConnection)),
		TouchUnmadeConnection(std::move(touchUnmadeConnection))
	{
	}

	template <typename Text>
	inline void TextFeature<Text>::HandleTouchStarted(const std::shared_ptr<Gestures::Touch> &touch)
	{
		using namespace std;

		if (mSuggestsCaret && Feature<Text>::CanGetValue())
		{
			const auto caret =
				touch->GetViewer()->ConsiderCaret
				(
					this,
					touch->GetSphereRelativeTo(Entity::GetSpace())->Center
				);

			if (caret)
			{
				mCaretsByTouch.emplace
				(
					piecewise_construct,
					tuple(touch),
					tuple
					(
						caret,
						touch->AddSphereChangedHandler
						(
							Entity::GetSpace(),
							std::bind
							(
								&TextFeature<Text>::HandleTouchMoved,
								this, touch
							)
						),
						touch->AddUnmadeHandler
						(
							std::bind
							(
								&TextFeature<Text>::HandleTouchUnmade,
								this, touch
							)
						)
					)
				);
			}
		}
	}

	template <typename Text>
	inline void TextFeature<Text>::HandleTouchMoved(const std::shared_ptr<Gestures::Touch> &touch)
	{
		if (mCaretsByTouch.count(touch))
		{
			auto sphere = touch->GetSphereRelativeTo(Feature<Text>::GetSpace());
			
			if (sphere)
			{
				// HACK: This is a hardcoded tolerance.
				// Nah, nevermind. Now that sphere-box intersect check is fixed, no additional tolerance needed.
				// In fact, attempting to add one made it worse since the interect check was wrong.
				//sphere->Radius += 0.01 * boost::units::si::meter;

				if (Feature<Text>::GetGestureBoundingBox().Intersects(*sphere))
				{
					const auto caret = mCaretsByTouch.at(touch).Caret;

					caret->StartAttachedSelection();
					caret->MoveTo(sphere->Center);
				}
				else
					mCaretsByTouch.erase(touch);
			}
			else
				mCaretsByTouch.erase(touch);
		}
	}

	template <typename Text>
	inline void TextFeature<Text>::HandleTouchUnmade(const std::shared_ptr<Gestures::Touch> &touch)
	{
		mCaretsByTouch.erase(touch);
	}

	// HACK: TextFeature uses it's own custom tolerance and decides on its own when the touch "ends" with respect to the feature.
	/*
	template <typename Text>
	inline void TextFeature<Text>::HandleTouchEnded(const std::shared_ptr<Gestures::Touch> &touch)
	{
		mCaretsByTouch.erase(touch);
	}
	*/

	template <typename Text>
	inline void TextFeature<Text>::HandleValueChanged(const std::optional<Text> &oldValue, const std::optional<Text> &newValue)
	{
		if (mTextChangeWarrented)
			mTextChangeWarrented = false;
		else
		{
			for (auto &&caret : mCarets)
				caret->mTextPosition.template any_cast<detail::SourceTextIterator<Text>>().Recache();

			FixCaretsFromValueChange
			(
				oldValue ? oldValue->length(Utils::Text::segment_type::CodeUnit) : std::string::npos,
				newValue ? newValue->length(Utils::Text::segment_type::CodeUnit) : 0
			);
		}
	}
}

#include "Kros/XrUi/TextCaret.hpp"

#endif
