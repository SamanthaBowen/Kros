#ifndef Unicorn_Xr_Widgets_Widget
#define Unicorn_Xr_Widgets_Widget

#include <memory>
#include <string>
#include <unordered_set>

#include <boost/qvm/vec.hpp>
#include <boost/signals2/signal.hpp>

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
			Widget() = default;
			Widget(const std::string &name);

			const boost::qvm::vec<double, 3> &GetSize() const;
			void SetSize(const boost::qvm::vec<double, 3> &size);

			template <typename Func>
			boost::signals2::connection AddSizeChangedHandler(Func &&func) { return mSizeChanged.connect(func); }

			template <typename Func>
			void RemoveSizeChangedHandler(Func &&func) { mSizeChanged.disconnect(func); }

			template <typename Func>
			boost::signals2::connection AddTargetedByGestureHandler(Func &&func) { return mTargetedByGesture.connect(func); }
			template <typename Func>
			void RemoveTargetedByGestureHandler(Func &&func) { mTargetedByGesture.disconnect(func); }

			template <typename Func>
			boost::signals2::connection AddUntargetedByGestureHandler(Func &&func) { return mUntargetedByGesture.connect(func); }
			template <typename Func>
			void RemoveUntargetedByGestureHandler(Func &&func) { mUntargetedByGesture.disconnect(func); }

			virtual bool GetGestureTargetable() const override;
		protected:
			virtual void HandlePointingStarted();
			virtual void HandlePointingEnded();
			virtual void HandleTouchStarted();
			virtual void HandleTouchEnded();
		private:
			boost::signals2::signal<void (const boost::qvm::vec<double, 3> &, const boost::qvm::vec<double, 3> &)> mSizeChanged;
			boost::qvm::vec<double, 3> mSize;

			boost::signals2::signal<void (std::shared_ptr<Gestures::Gesture>)> mTargetedByGesture;
			boost::signals2::signal<void (std::shared_ptr<Gestures::Gesture>)> mUntargetedByGesture;

			std::unordered_set<std::shared_ptr<const Gestures::Gesture>> mGestures;
			int mPointingCount;
			int mTouchCount;

			using Entity::SetGestureBoundingBox;

			virtual void OnTargetedByGesture(std::shared_ptr<Gestures::Gesture> gesture) override;
			virtual void OnUntargetedByGesture(std::shared_ptr<Gestures::Gesture> gesture) override;
	};
}
}
}

#endif
