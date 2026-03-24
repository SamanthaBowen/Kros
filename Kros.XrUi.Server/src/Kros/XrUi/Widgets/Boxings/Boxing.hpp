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

#ifndef Kros_XrUi_Widgets_Boxings_Boxing_hpp
#define Kros_XrUi_Widgets_Boxings_Boxing_hpp

#include <memory>
#include <unordered_map>

#include <boost/signals2/connection.hpp>
#include <boost/signals2/signal.hpp>
#include <Kros/Utils/Geometry/Vec.hpp>

#include "Kros/XrUi/SimpleUiElement.hpp"
#include "Kros/XrUi/Gestures/Grab.hpp"
#include "Kros/XrUi/Gestures/RelativeGrab.hpp"
#include "Kros/XrUi/Layout/BoxThicknessSpec.hpp"
#include "Kros/XrUi/Sources/WrapperSource.hpp"

namespace Kros::XrUi::Widgets
{
	class BoxingFrame;

	namespace Containers
	{
		class Container;
	}

	//! \brief Visual cell of Widget.
	class Boxing :
		public SimpleUiElement
	{
		friend Widget;
		friend Containers::Container;

		public:
			virtual ~Boxing();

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

			std::unique_ptr<BoxingFrame> mFrame;
			bool mAllowUserMovement;
			Utils::Geometry::Vec3<bool> mResizability;

			boost::signals2::signal<void (bool grabbed)> mGrabbedChanged;
			std::unordered_map<std::shared_ptr<Gestures::Grab>, GrabInfo> mGrabs;

			boost::qvm::vec<Geometry::Length, 3> mInnerPositionDelta;
			boost::qvm::vec<Geometry::Length, 3> mSizeDelta;

			Boxing(Widget *inner);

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
	inline boost::signals2::connection Boxing::AddGrabbedChangedHandler(Handler &&handler)
	{
		return mGrabbedChanged.connect(std::forward<Handler>(handler));
	}
}

#endif
