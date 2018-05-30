#ifndef Unicorn_Xr_Widgets_Compartment_hpp
#define Unicorn_Xr_Widgets_Compartment_hpp

#include <memory>
#include <unordered_map>

#include <boost/signals2/connection.hpp>
#include <boost/signals2/signal.hpp>

#include "Unicorn/Xr/Gestures/Grab.hpp"
#include "Unicorn/Xr/Gestures/RelativeGrab.hpp"

#include "Widget.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Widgets
{
	namespace Containers
	{
		class Panel;
		class Space;
		class FreeformSpace;
		class LinearSpace;
		class BookContainer;
	}

	namespace Fencing
	{
		class Fence;
	}

	class Compartment :
		public Widget
	{
		friend class Containers::Panel;
		friend class Containers::Space;

		// TODO: Allow any container to construct the Compartment?
		friend class Containers::BookContainer;

		public:
			virtual bool GetTouchTargetable() const override;
			virtual bool GetGrabTargetable() const override;

			std::shared_ptr<Widget> GetInnerWidget() const;

			bool GetFenceVisible() const;
			void SetFenceVisible(bool fenceVisible);

			void SetFenceHighlighted(bool highlighted);

			bool GetAllowUserMovement() const;
			void SetAllowUserMovement(bool allowUserMovement);

			boost::qvm::vec<bool, 3> GetUserResizableDimensions() const;
			void SetUserResizableDimensions(const boost::qvm::vec<bool, 3> &userResizableDimensions);
			void SetUserResizableDimensions(bool x, bool y, bool z);

			template <typename Func>
			boost::signals2::connection AddInnerIsAutoSizedChangedHandler(Func &&func) { return mInnerIsAutoSizedChanged.connect(func); }
			template <typename Func>
			void RemoveInnerIsAutoSizedChangedHandler(Func &&func) { mInnerIsAutoSizedChanged.disconnect(func); }

			bool GetGrabbed() const;

			template <typename Func>
			boost::signals2::connection AddGrabbedChangedHandler(Func &&func) { return mGrabbedChanged.connect(func); }
			template <typename Func>
			void RemoveGrabbedChangedHandler(Func &&func) { mGrabbedChanged.disconnect(func); }

			boost::qvm::vec<double, 3> GetPadding() const;
			boost::qvm::vec<double, 3> GetPaddingSizeDelta() const;
		protected:
			virtual void HandleTouchStarted(const std::shared_ptr<Gestures::Touch> &touch) override;
			virtual void HandleTouchEnded(const std::shared_ptr<Gestures::Touch> &touch) override;
			virtual void HandleGrabStarted(const std::shared_ptr<Gestures::Grab> &grab) override;
			virtual void HandleGrabEnded(const std::shared_ptr<Gestures::Grab> &grab) override;
		private:
			struct GrabInfo
			{
				std::shared_ptr<Gestures::RelativeGrab> Relative;
				boost::signals2::scoped_connection PoseChangedConnection;

				GrabInfo(const std::shared_ptr<Gestures::RelativeGrab> &relative, boost::signals2::connection &&poseChangedConnection) :
					Relative(relative),
					PoseChangedConnection(std::move(poseChangedConnection))
				{
				}
			};

			std::shared_ptr<Widget> mInner;
			boost::signals2::signal<void (bool oldIsAutoSized, bool newIsAutoSized)> mInnerIsAutoSizedChanged;
			boost::signals2::scoped_connection mInnerPoseChangedConnection;
			boost::signals2::scoped_connection mInnerSizeChangedConnection;
			boost::signals2::scoped_connection mInnerSizeSpecsChangedConnection;
			boost::signals2::scoped_connection mInnerIsAutoSizedChangedConnection;

			std::shared_ptr<Fencing::Fence> mFence;
			boost::signals2::scoped_connection mFencePieceGrabChangedConnection;
			Pose mPoseOriginalLayout;

			bool mAllowUserMovement;
			boost::qvm::vec<bool, 3> mUserResizableDimensions;

			boost::signals2::signal<void (bool grabbed)> mGrabbedChanged;
			std::unordered_map<std::shared_ptr<Gestures::Grab>, GrabInfo> mGrabs;

			Compartment(std::shared_ptr<Widget> inner, std::shared_ptr<Fencing::Fence> fence);

			void HandleGrabStartedImpl(const std::shared_ptr<Gestures::Grab> &grab);
			void HandleGrabEndedImpl(const std::shared_ptr<Gestures::Grab> &grab);

			virtual void HandleThemeChanged() override;
			virtual void HandleSizeChanged(const boost::qvm::vec<double, 3> &oldSize, const boost::qvm::vec<double, 3> &newSize) override;

			void HandleInnerPoseChanged(const Pose &newInnerPose);
			void HandleInnerSizeChanged();
			void HandleInnerSizeSpecsChanged(const SizeSpecs &oldSizeSpecs, const SizeSpecs &newSizeSpecs);
			void HandleInnerIsAutoSizedChanged(bool oldIsAutoSized, bool newIsAutoSized);
			void HandleGrabMove(std::shared_ptr<Gestures::Grab> grab, const Pose &oldPose, const Pose &newPose);

			void UpdateSize();
			void UpdateSizeSpecs();
	};

	inline void Compartment::SetUserResizableDimensions(bool x, bool y, bool z)
	{
		SetUserResizableDimensions(boost::qvm::vec<bool, 3>{x, y, z});
	}
}
}
}

#endif
