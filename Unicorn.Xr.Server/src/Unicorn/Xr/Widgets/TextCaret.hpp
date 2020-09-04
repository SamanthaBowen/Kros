#ifndef Unicorn_Xr_Widgets_TextCaret_hpp
#define Unicorn_Xr_Widgets_TextCaret_hpp

#include <memory>

#include <boost/qvm/vec.hpp>
#include <boost/signals2/connection.hpp>

#include <Unicorn/Utils/Text/any_text.hpp>
#include <Unicorn/Utils/Text/any_text_iterator.hpp>

#include "Unicorn/Xr/detail/Parts/Cube.hpp"
#include "Unicorn/Xr/Input/TextUnit.hpp"
#include "Unicorn/Xr/Layout/Direction.hpp"

#include "Widget.hpp"

namespace Unicorn::Xr
{
	class Viewer;

	namespace Gestures
	{
		class RelativeGrab;
	}

	namespace Widgets
	{
		class TextSelection;

		namespace Features
		{
			class TextFeatureBase;

			template <typename Text>
			class TextFeature;
		}

		class TextCaret :
			public Widget
		{
			friend class TextSelection;
			friend class Features::TextFeatureBase;

			template <typename Text>
			friend class Features::TextFeature;

			public:
				TextCaret
				(
					Viewer *viewer,
					Features::TextFeatureBase *textFeature,
					const boost::qvm::vec<Geometry::Length, 3> &spacePosition
				);

				TextCaret
				(
					Viewer *viewer,
					Features::TextFeatureBase *textFeature,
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
				Features::TextFeatureBase *mText;
				Utils::Text::any_text_iterator mTextPosition;
				std::unique_ptr<Xr::detail::Parts::Cube> mCube;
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
}

#include "TextSelection.hpp"
#include "Unicorn/Xr/Viewer.hpp"

#endif
