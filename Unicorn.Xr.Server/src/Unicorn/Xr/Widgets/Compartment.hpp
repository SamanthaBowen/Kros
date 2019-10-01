#ifndef Unicorn_Xr_Widgets_Compartment_hpp
#define Unicorn_Xr_Widgets_Compartment_hpp

#include <memory>
#include <unordered_map>

#include <boost/signals2/connection.hpp>
#include <boost/signals2/signal.hpp>

#include "Unicorn/Xr/Gestures/Grab.hpp"
#include "Unicorn/Xr/Gestures/RelativeGrab.hpp"
#include "Unicorn/Xr/Layout/BoxThicknessSpec.hpp"
#include "Unicorn/Xr/Sources/WrapperSource.hpp"

#include "Widget.hpp"

namespace Unicorn::Xr::Widgets
{
	namespace detail::Framing
	{
		class Frame;
	}

	namespace Containers
	{
		class Container;
		class FreeformSpace;
		class LinearSpace;
	}

	class Compartment :
		public Widget
	{
		friend class Containers::Container;

		public:
			virtual ~Compartment();

			virtual bool GetTouchTargetable() const override;
			virtual bool GetGrabTargetable() const override;

			Widget *GetInnerWidget() const;

			bool GetFrameVisible() const;
			void SetFrameVisible(bool frameVisible);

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

			Layout::BoxThicknessSpec GetPadding() const;
			Layout::BoxThicknessSpec GetMargin() const;
			Layout::BoxThicknessSpec GetFramePadding() const;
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

				GrabInfo
				(
					const std::shared_ptr<Gestures::RelativeGrab> &relative,
					boost::signals2::connection &&poseChangedConnection
				);
			};

			std::shared_ptr<Sources::Source<Layout::BoxThicknessSpec>>
			CreateDefaultPaddingSource
			(
				Containers::Container *container
			);
			
			std::shared_ptr<Sources::Source<Layout::BoxThicknessSpec>>
			CreateDefaultMarginSource
			(
				Containers::Container *container
			);
			
			std::shared_ptr<Sources::Source<Layout::BoxThicknessSpec>>
			CreateDefaultFramePaddingSource
			(
				Containers::Container *container
			);

			Widget *mInner;
			boost::signals2::signal<void (bool oldIsAutoSized, bool newIsAutoSized)> mInnerIsAutoSizedChanged;
			boost::signals2::scoped_connection mInnerPoseChangedConnection;
			boost::signals2::scoped_connection mInnerSizeChangedConnection;
			boost::signals2::scoped_connection mInnerSizeConstraintsChangedConnection;
			boost::signals2::scoped_connection mInnerIsAutoSizedChangedConnection;

			std::unique_ptr<detail::Framing::Frame> mFrame;
			Pose mPoseOriginalLayout;

			bool mAllowUserMovement;
			boost::qvm::vec<bool, 3> mUserResizableDimensions;

			Sources::WrapperSource<Layout::BoxThicknessSpec> mPaddingSource;
			Sources::WrapperSource<Layout::BoxThicknessSpec> mMarginSource;
			Sources::WrapperSource<Layout::BoxThicknessSpec> mFramePaddingSource;

			boost::signals2::signal<void (bool grabbed)> mGrabbedChanged;
			std::unordered_map<std::shared_ptr<Gestures::Grab>, GrabInfo> mGrabs;

			Compartment(Containers::Container *container, Widget *inner);

			boost::qvm::vec<Geometry::Length, 3> GetInnerPositionDelta() const;
			boost::qvm::vec<Geometry::Length, 3> GetSizeDelta() const;
			
			void HandleGrabStartedImpl(const std::shared_ptr<Gestures::Grab> &grab);
			void HandleGrabEndedImpl(const std::shared_ptr<Gestures::Grab> &grab);

			virtual void HandleThemeChanged() override;
			virtual void HandleSizeChanged(const Geometry::Size &oldSize, const Geometry::Size &newSize) override;
			virtual void HandleLayoutFlowChanged(const Layout::Flow &oldLayoutFlow, const Layout::Flow &newLayoutFlow) override;

			void HandleInnerPoseChanged(const Pose &newInnerPose);
			void HandleInnerSizeChanged();
			void HandleInnerSizeConstraintsChanged(const SizeConstraints &oldSizeConstraints, const SizeConstraints &newSizeConstraints);
			void HandleInnerIsAutoSizedChanged(bool oldIsAutoSized, bool newIsAutoSized);
			void HandleGrabMove(std::shared_ptr<Gestures::Grab> grab, const Pose &oldPose, const Pose &newPose);

			void UpdateMarginAndPadding();
			void UpdateSize();
			void UpdateSizeConstraints();
	};

	inline void Compartment::SetUserResizableDimensions(bool x, bool y, bool z)
	{
		SetUserResizableDimensions(boost::qvm::vec<bool, 3>{x, y, z});
	}
}

#include "detail/Framing/Frame.hpp"

#endif
