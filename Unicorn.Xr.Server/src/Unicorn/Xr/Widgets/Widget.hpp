#ifndef Unicorn_Xr_Widgets_Widget
#define Unicorn_Xr_Widgets_Widget

#include <memory>
#include <string>
#include <unordered_map>

#include <boost/qvm/vec.hpp>
#include <boost/signals2/signal.hpp>

#include "Unicorn/Xr/Entity.hpp"

namespace Unicorn
{
namespace Xr
{
	namespace Gestures
	{
		class Grab;
		class Push;
		class Touch;
	}

	namespace Widgets
	{
		class Widget :
			public Entity
		{
			public:
				Widget();
				Widget(const Utils::Text::utf8 &name);

				const boost::qvm::vec<double, 3> &GetSize() const;
				void SetSize(const boost::qvm::vec<double, 3> &size);
				void SetSize(double width, double height, double depth);

				template <typename Func>
				boost::signals2::connection AddSizeChangedHandler(Func &&func) { return mSizeChanged.connect(func); }
				template <typename Func>
				void RemoveSizeChangedHandler(Func &&func) { mSizeChanged.disconnect(func); }

				const boost::qvm::vec<double, 3> &GetPreferredSize() const;
				const boost::qvm::vec<bool, 3> &GetAutoSizing() const;

				template <typename Func>
				boost::signals2::connection AddPreferredSizeChangedHandler(Func &&func) { return mSizePreferredChanged.connect(func); }
				template <typename Func>
				void RemovePreferredSizeChangedHandler(Func &&func) { mSizePreferredChanged.disconnect(func); }

				virtual boost::optional<Flow::ContentFlow> GetSpecifiedFlow() const override;
				void SetFlow(boost::optional<Flow::ContentFlow> flow);

				template <typename Func>
				boost::signals2::connection AddTargetedByGestureHandler(Func &&func) { return mTargetedByGesture.connect(func); }
				template <typename Func>
				void RemoveTargetedByGestureHandler(Func &&func) { mTargetedByGesture.disconnect(func); }

				template <typename Func>
				boost::signals2::connection AddUntargetedByGestureHandler(Func &&func) { return mUntargetedByGesture.connect(func); }
				template <typename Func>
				void RemoveUntargetedByGestureHandler(Func &&func) { mUntargetedByGesture.disconnect(func); }
			protected:
				void SetPreferredSize(const boost::qvm::vec<double, 3> &preferredSize);
				void SetPreferredSize(double preferredWidth, double preferredHeight, double preferredDepth);
				void SetAutoSizing(const boost::qvm::vec<bool, 3> &autoSizing);
				void SetAutoSizing(bool autoSizedWidth, bool autoSizedHeight, bool autoSizedDepth);
				bool GetIsBeingTouched() const;

				virtual void HandleSizeChanged(const boost::qvm::vec<double, 3> &oldSize, const boost::qvm::vec<double, 3> &newSize);

				virtual void HandlePointingStarted();
				virtual void HandlePointingEnded();
				virtual void HandleTouchStarted(const std::shared_ptr<Gestures::Touch> &touch);
				virtual void HandleTouchEnded(const std::shared_ptr<Gestures::Touch> &touch);
				virtual void HandleGrabStarted(const std::shared_ptr<Gestures::Grab> &grab);
				virtual void HandleGrabEnded(const std::shared_ptr<Gestures::Grab> &grab);
				virtual void HandlePushStarted(const std::shared_ptr<Gestures::Push> &push);
				virtual void HandlePushEnded(const std::shared_ptr<Gestures::Push> &push);
			private:
				struct GestureSubscription
				{
					boost::signals2::scoped_connection UnmadeConnection;

					GestureSubscription(boost::signals2::connection &&unmadeConnection);
				};

				boost::signals2::signal<void (const boost::qvm::vec<double, 3> &, const boost::qvm::vec<double, 3> &)> mSizeChanged;
				boost::qvm::vec<double, 3> mSize;

				boost::signals2::signal<void (const boost::qvm::vec<double, 3> &, const boost::qvm::vec<double, 3> &)> mSizePreferredChanged;
				boost::qvm::vec<double, 3> mSizePreferred;

				boost::qvm::vec<bool, 3> mAutoSizing;
				bool mIsAutoSizedAny;

				boost::optional<Flow::ContentFlow> mFlowSpecified;

				boost::signals2::signal<void (std::shared_ptr<Gestures::Gesture>)> mTargetedByGesture;
				boost::signals2::signal<void (std::shared_ptr<Gestures::Gesture>)> mUntargetedByGesture;

				std::unordered_map<std::shared_ptr<const Gestures::Gesture>, GestureSubscription> mGestureSubscriptions;
				int mPointingCount;
				int mTouchCount;

				using Entity::OnSpecifiedFlowChange;
				using Entity::SetGestureBoundingBox;

				boost::qvm::vec<double, 3> GetAutomaticSize() const;
				void SetSizeInternal(const boost::qvm::vec<double, 3> &size);

				virtual void OnTargetedByGesture(std::shared_ptr<Gestures::Gesture> gesture) override final;
				virtual void OnUntargetedByGesture(std::shared_ptr<Gestures::Gesture> gesture) override final;
		};

		inline const boost::qvm::vec<double, 3> &Widget::GetSize() const
		{
			return mSize;
		}

		inline void Widget::SetSize(double width, double height, double depth)
		{
			SetSize(boost::qvm::vec<double, 3>{{width, height, depth}});
		}

		inline const boost::qvm::vec<double, 3> &Widget::GetPreferredSize() const
		{
			return mSizePreferred;
		}

		inline void Widget::SetPreferredSize(double preferredWidth, double preferredHeight, double preferredDepth)
		{
			SetPreferredSize({preferredWidth, preferredHeight, preferredDepth});
		}

		inline const boost::qvm::vec<bool, 3> &Widget::GetAutoSizing() const
		{
			return mAutoSizing;
		}

		inline void Widget::SetAutoSizing(bool autoSizedWidth, bool autoSizedHeight, bool autoSizedDepth)
		{
			SetAutoSizing({autoSizedWidth, autoSizedHeight, autoSizedDepth});
		}
	}
}
}

#include "../Gestures/Grab.hpp"
#include "../Gestures/Push.hpp"
#include "../Gestures/Touch.hpp"

#endif
