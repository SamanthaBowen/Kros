#ifndef Unicorn_Xr_Widgets_TextCaret_hpp
#define Unicorn_Xr_Widgets_TextCaret_hpp

#include <memory>

#include <boost/qvm/vec.hpp>
#include <boost/signals2/connection.hpp>

#include <Unicorn/Utils/Text/any_text.hpp>
#include <Unicorn/Utils/Text/any_text_iterator.hpp>

#include "Unicorn/Xr/Flow/ContentDirection.hpp"
#include "Unicorn/Xr/Input/TextUnit.hpp"

#include "Widget.hpp"

namespace Unicorn
{
namespace Xr
{
	namespace detail
	{
	namespace Parts
	{
		class Cube;
	}
	}

	namespace Gestures
	{
		class RelativeGrab;
	}

	namespace Viewers
	{
		class Viewer;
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
					const std::shared_ptr<Viewers::Viewer> &viewer,
					const std::shared_ptr<Features::TextFeatureBase> &textFeature,
					const boost::qvm::vec<Geometry::Length, 3> &spacePosition
				);

				TextCaret
				(
					const std::shared_ptr<Viewers::Viewer> &viewer,
					const std::shared_ptr<Features::TextFeatureBase> &textFeature,
					Utils::Text::any_text_iterator textPosition
				);

				virtual bool GetGrabTargetable() const override;

				void RemoveSelf();

				std::shared_ptr<Viewers::Viewer> GetViewer() const;
				Utils::Text::any_text_iterator GetTextPosition() const;

				template <typename Func>
				boost::signals2::connection AddTextPositionChangedHandler(Func &&func) { return mTextPositionChanged.connect(func); }

				void MoveTo(const boost::qvm::vec<Geometry::Length, 3> &spacePosition);
				void MoveTo(const Utils::Text::any_text_iterator &textPosition);
				void Move(Flow::ContentDirection direction, Input::TextUnit unit = Input::TextUnit::Character);
				void Offset(Utils::Text::segment_type segmentType, ssize_t amount);
				void Align(Utils::Text::segment_type segmentType);
				void Delete(Flow::ContentDirection direction, Input::TextUnit unit = Input::TextUnit::Character);
				void Insert(const Utils::Text::any_text &text);

				std::shared_ptr<TextSelection> GetAttachedSelection() const;
				void StartAttachedSelection();
				void StopAttachedSelection();
			protected:
				virtual void HandleThemeChanged() override;
			private:
				boost::signals2::signal
				<
					void(const Utils::Text::any_text_iterator &newIter)
				> mTextPositionChanged;

				std::shared_ptr<Viewers::Viewer> mViewer;
				std::shared_ptr<Features::TextFeatureBase> mText;
				Utils::Text::any_text_iterator mTextPosition;
				std::shared_ptr<detail::Parts::Cube> mCube;
				std::shared_ptr<TextSelection> mSelection;

				std::shared_ptr<Gestures::RelativeGrab> mGrab;
				boost::signals2::connection mGrabUnmadeConnection;
				boost::signals2::connection mGrabMoveConnection;
				boost::qvm::vec<Geometry::Length, 3> mTargetPosition;

				virtual void HandleSizeChanged(const Geometry::Size &oldSize, const Geometry::Size &newSize) override;
				virtual void HandleGrabStarted(const std::shared_ptr<Gestures::Grab> &grab) override;

				void AttachGrab(const std::shared_ptr<Gestures::Grab> &grab);
				void OnTextPositionChanged();
				void UpdateSelectedAll();
				void OnGrabMoved(const Pose &oldPose, const Pose &newPose);
				void UpdateSize();
		};
	}
}
}

#include "TextSelection.hpp"
#include "Unicorn/Xr/Viewers/Viewer.hpp"

#endif
