#ifndef Unicorn_Xr_Widgets_Widget
#define Unicorn_Xr_Widgets_Widget

#include <memory>
#include <string>
#include <unordered_map>

#include <boost/qvm/vec.hpp>
#include <boost/signals2/signal.hpp>

#include "../Gestures/Grab.hpp"
#include "../Gestures/Push.hpp"
#include "../Entity.hpp"

namespace Unicorn
{
namespace Xr
{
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
			virtual void HandleSizeChanged(const boost::qvm::vec<double, 3> &oldSize, const boost::qvm::vec<double, 3> &newSize);

			virtual void HandlePointingStarted();
			virtual void HandlePointingEnded();
			virtual void HandleTouchStarted();
			virtual void HandleTouchEnded();
			virtual void HandleGrabStarted(std::shared_ptr<Gestures::Grab> grab);
			virtual void HandleGrabEnded(std::shared_ptr<Gestures::Grab> grab);
			virtual void HandlePushStarted(std::shared_ptr<Gestures::Push> push);
			virtual void HandlePushEnded(std::shared_ptr<Gestures::Push> push);
		private:
			struct GestureSubscription
			{
				boost::signals2::scoped_connection UnmadeConnection;

				GestureSubscription(boost::signals2::connection &&unmadeConnection);
			};

			boost::signals2::signal<void (const boost::qvm::vec<double, 3> &, const boost::qvm::vec<double, 3> &)> mSizeChanged;
			boost::qvm::vec<double, 3> mSize;

			boost::optional<Flow::ContentFlow> mFlowSpecified;

			boost::signals2::signal<void (std::shared_ptr<Gestures::Gesture>)> mTargetedByGesture;
			boost::signals2::signal<void (std::shared_ptr<Gestures::Gesture>)> mUntargetedByGesture;

			std::unordered_map<std::shared_ptr<const Gestures::Gesture>, GestureSubscription> mGestureSubscriptions;
			int mPointingCount;
			int mTouchCount;

			using Entity::OnSpecifiedFlowChange;
			using Entity::SetGestureBoundingBox;

			virtual void OnTargetedByGesture(std::shared_ptr<Gestures::Gesture> gesture) override final;
			virtual void OnUntargetedByGesture(std::shared_ptr<Gestures::Gesture> gesture) override final;
	};

	inline void Widget::SetSize(double width, double height, double depth)
	{
		SetSize(boost::qvm::vec<double, 3>{{width, height, depth}});
	}
}
}
}

#endif
