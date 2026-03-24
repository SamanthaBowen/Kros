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

#ifndef Kros_XrUi_TextCaret_hpp
#define Kros_XrUi_TextCaret_hpp

#include <memory>

#include <boost/qvm/vec.hpp>
#include <boost/signals2/connection.hpp>

#include <Kros/Utils/Text/any_text.hpp>
#include <Kros/Utils/Text/any_text_iterator.hpp>

#include "Kros/XrUi/detail/Parts/Cube.hpp"
#include "Kros/XrUi/Input/TextUnit.hpp"
#include "Kros/XrUi/Layout/Direction.hpp"

#include "SimpleUiElement.hpp"

namespace Kros::XrUi
{
	class Viewer;

	namespace Gestures
	{
		class RelativeGrab;
	}

	class TextSelection;

	namespace Widgets::Features
	{
		class TextFeatureBase;

		template <typename Text>
		class TextFeature;
	}

	class TextCaret :
		public SimpleUiElement
	{
		friend TextSelection;
		friend Widgets::Features::TextFeatureBase;

		template <typename Text>
		friend class Widgets::Features::TextFeature;

		public:
			TextCaret
			(
				Viewer *viewer,
				Widgets::Features::TextFeatureBase *textFeature,
				const boost::qvm::vec<Geometry::Length, 3> &spacePosition
			);

			TextCaret
			(
				Viewer *viewer,
				Widgets::Features::TextFeatureBase *textFeature,
				Utils::Text::any_text_iterator textPosition
			);
			
			virtual ~TextCaret();

			Viewer *GetViewer() const;
			Utils::Text::any_text_iterator GetTextPosition() const;

			Utils::Text::any_text_iterator GetOffsetTextPosition
			(
				Layout::Direction direction,
				Input::TextUnit unit = Input::TextUnit::Character
			) const;

			void RemoveSelf();

			template <typename Func>
			boost::signals2::connection AddRemovedHandler(Func &&func) const { return mRemoved.connect(func); }

			template <typename Func>
			boost::signals2::connection AddTextPositionChangedHandler(Func &&func) { return mTextPositionChanged.connect(func); }

			void MoveTo(const boost::qvm::vec<Geometry::Length, 3> &spacePosition);
			void MoveTo(const Utils::Text::any_text_iterator &textPosition);
			void Move(Layout::Direction direction, Input::TextUnit unit = Input::TextUnit::Character);
			void Offset(Utils::Text::segment_type segmentType, ssize_t amount);
			void Align(Utils::Text::segment_type segmentType);
			void Erase(const Utils::Text::any_text_iterator &textPosition);
			void Erase(Layout::Direction direction, Input::TextUnit unit = Input::TextUnit::Character);
			void Insert(const Utils::Text::any_text &text);

			TextSelection *GetAttachedSelection();
			const TextSelection *GetAttachedSelection() const;
			void StartAttachedSelection();
			void StopAttachedSelection();
		protected:
			virtual void HandleEffectiveStyleChanged(const Styling::Style &oldStyle, const Styling::Style &newStyle) override;
			virtual void HandleThemeChanged() override;
		private:
			mutable boost::signals2::signal<void()> mRemoved;

			boost::signals2::signal
			<
				void(const Utils::Text::any_text_iterator &newIter)
			> mTextPositionChanged;

			Viewer *mViewer;
			Widgets::Features::TextFeatureBase *mText;
			Utils::Text::any_text_iterator mTextPosition;
			std::unique_ptr<XrUi::detail::Parts::Cube> mCube;
			std::unique_ptr<TextSelection> mSelection;
			std::unique_ptr<TextCaret> mSecondaryCaret;

			std::shared_ptr<Gestures::RelativeGrab> mGrab;
			boost::signals2::scoped_connection mGrabUnmadeConnection;
			boost::signals2::scoped_connection mGrabMoveConnection;
			boost::qvm::vec<Geometry::Length, 3> mTargetPosition;

			virtual void HandleSizeChanged(const Geometry::Size &oldSize, const Geometry::Size &newSize) override;
			virtual void HandleGrabStarted(const std::shared_ptr<Gestures::Grab> &grab) override;

			virtual bool GetGrabTargetableImpl() const override;

			void AttachGrab(const std::shared_ptr<Gestures::Grab> &grab);
			void OnTextPositionChanged();
			void UpdateSelectedAll();
			void OnGrabMoved(const Pose &oldPose, const Pose &newPose);
			void UpdateSize();
	};
}

#include "TextSelection.hpp"
#include "Kros/XrUi/Viewer.hpp"

#endif
