#ifndef Unicorn_Xr_Widgets_Cell_hpp
#define Unicorn_Xr_Widgets_Cell_hpp

#include <memory>
#include <unordered_map>

#include <boost/signals2/connection.hpp>

#include "../Gestures/Grab.hpp"
#include "../Gestures/RelativeGrab.hpp"

#include "Widget.hpp"
#include "Fencing/Fence.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Widgets
{
	class Compartment :
		public Widget
	{
		public:
			Compartment(std::shared_ptr<Widget> inner);

			virtual bool GetGrabTargetable() const override;
			virtual void HandleGrabStarted(std::shared_ptr<Gestures::Grab> grab) override;
			virtual void HandleGrabEnded(std::shared_ptr<Gestures::Grab> grab) override;

			std::shared_ptr<Widget> GetInnerWidget() const;

			bool GetFenceVisible() const;
			void SetFenceVisible(bool fenceVisible);

			bool GetAllowUserMovement() const;
			void SetAllowUserMovement(bool allowUserMovement);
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
			std::shared_ptr<Fencing::Fence> mFence;
			Pose mPoseOriginalLayout;

			bool mAllowUserMovement;

			std::unordered_map<std::shared_ptr<Gestures::Grab>, GrabInfo> mGrabs;

			void HandleSizeChanged(const boost::qvm::vec<double, 3> &newSize);
			void HandleGrabMove(std::shared_ptr<Gestures::Grab> grab, const Pose &oldPose, const Pose &newPose);
	};
}
}
}

#endif
