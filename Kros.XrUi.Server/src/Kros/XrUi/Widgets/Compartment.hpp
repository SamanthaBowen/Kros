#ifndef Kros_XrUi_Widgets_Compartment_hpp
#define Kros_XrUi_Widgets_Compartment_hpp

#include <memory>
#include <unordered_map>

#include <boost/signals2/connection.hpp>
#include <boost/signals2/signal.hpp>

#include "Kros/XrUi/SimpleUiElement.hpp"
#include "Kros/XrUi/Gestures/Grab.hpp"
#include "Kros/XrUi/Gestures/RelativeGrab.hpp"
#include "Kros/XrUi/Layout/BoxThicknessSpec.hpp"
#include "Kros/XrUi/Sources/WrapperSource.hpp"

namespace Kros::XrUi::Widgets
{
	namespace detail::Framing
	{
		class Frame;
	}

	namespace Containers
	{
		class Container;
	}

	//! \brief Visual cell of Widget.
	class Compartment :
		public SimpleUiElement
	{
		friend Widget;
		friend Containers::Container;

		public:
			virtual ~Compartment();

			Widget *GetInnerWidget() const;

			void SetFenceHighlighted(bool highlighted);
			bool GetGrabbed() const;

			template <typename Handler>
			boost::signals2::connection AddGrabbedChangedHandler(Handler &&handler);
		protected:
			virtual void HandleTouchStarted(const std::shared_ptr<Gestures::Touch> &touch) override;
			virtual void HandleTouchEnded(const std::shared_ptr<Gestures::Touch> &touch) override;
			virtual void HandleGrabStarted(const std::shared_ptr<Gestures::Grab> &grab) override;
			virtual void HandleGrabEnded(const std::shared_ptr<Gestures::Grab> &grab) override;
		private:
			struct GrabInfo
			{
				boost::signals2::scoped_connection RootPoseChangedConnection;

				GrabInfo
				(
					boost::signals2::connection &&rootPoseChangedConnection
				);
			};

			Widget *mInner;
			boost::signals2::scoped_connection mInnerStyleEffectiveIsPresentedChangedConnection;
			boost::signals2::scoped_connection mInnerStyleEffectiveChangedConnection;

			std::unique_ptr<detail::Framing::Frame> mFrame;
			bool mAllowUserMovement;
			boost::qvm::vec<bool, 3> mResizability;

			boost::signals2::signal<void (bool grabbed)> mGrabbedChanged;
			std::unordered_map<std::shared_ptr<Gestures::Grab>, GrabInfo> mGrabs;

			boost::qvm::vec<Geometry::Length, 3> mInnerPositionDelta;
			boost::qvm::vec<Geometry::Length, 3> mSizeDelta;

			Compartment(Widget *inner);

			boost::qvm::vec<Geometry::Length, 3> GetInnerPositionDelta() const;
			boost::qvm::vec<Geometry::Length, 3> GetSizeDelta() const;

			bool GetAllowUserMovement() const;
			void SetAllowUserMovement(bool allowUserMovement);

			virtual bool GetTouchTargetableImpl() const override;
			virtual bool GetGrabTargetableImpl() const override;

			void HandleGrabStartedImpl(const std::shared_ptr<Gestures::Grab> &grab);
			void HandleGrabEndedImpl(const std::shared_ptr<Gestures::Grab> &grab);

			virtual void HandleSizeChanged(const Geometry::Size &oldSize, const Geometry::Size &newSize) override;
			virtual void HandleEffectiveStyleChanged(const Styling::Style &oldStyle, const Styling::Style &newStyle) override;

			void HandleInnerEffectiveIsPresentedChanged(bool newEffectiveIsPresented);
			void HandleInnerEffectiveStyleChanged(const Styling::Style &oldStyle, const Styling::Style &newStyle);
			void HandleGrabMove(std::shared_ptr<Gestures::Grab> grab, const Pose &oldRootPose, const Pose &newRootPose);

			void UpdateBoxing();
	};

	template <typename Handler>
	inline boost::signals2::connection Compartment::AddGrabbedChangedHandler(Handler &&handler)
	{
		return mGrabbedChanged.connect(std::forward<Handler>(handler));
	}
}

#include "detail/Framing/Frame.hpp"

#endif
