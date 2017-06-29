#ifndef Unicorn_Xr_Widgets_detail_ButtonBlock_hpp
#define Unicorn_Xr_Widgets_detail_ButtonBlock_hpp

#include <memory>
#include <unordered_map>

#include "../Widget.hpp"

namespace Unicorn
{
namespace Xr
{
	namespace Gestures
	{
		class RelativeGrab;
	}

	namespace Parts
	{
		class Cube;
	}

	namespace Widgets
	{
	namespace detail
	{
		class ButtonBlock :
			public Widget
		{
			public:
				ButtonBlock();

				virtual bool GetGrabTargetable() const override;
				virtual bool GetPushTargetable() const override;

				bool GetHighlighted() const;
				void SetHighlighted(bool highlighted);

				double GetMinZ() const;
				void SetMinZ(double minZ);

				double GetMaxZ() const;
				void SetMaxZ(double maxZ);

				void CancelAllGestures();
			private:
				struct GrabInfo
				{
					std::shared_ptr<Gestures::RelativeGrab> Relative;
					double Travel;
					boost::signals2::scoped_connection MoveConnection;

					GrabInfo(const std::shared_ptr<Gestures::RelativeGrab> &relative, boost::signals2::connection &&moveConnection);
				};

				double mMinZ;
				double mMaxZ;

				std::shared_ptr<Parts::Cube> mCube;

				std::unordered_map<std::shared_ptr<Gestures::Grab>, GrabInfo> mGrabs;
				std::unordered_map<std::shared_ptr<Gestures::Push>, boost::signals2::connection> mPushes;

				virtual void HandleSizeChanged(const boost::qvm::vec<double, 3> &oldSize, const boost::qvm::vec<double, 3> &newSize) override;
				void UpdateParts();

				virtual void HandleGrabStarted(std::shared_ptr<Gestures::Grab> grab) override;
				virtual void HandleGrabEnded(std::shared_ptr<Gestures::Grab> grab) override;
				virtual void HandlePushStarted(std::shared_ptr<Gestures::Push> grab) override;
				virtual void HandlePushEnded(std::shared_ptr<Gestures::Push> grab) override;

				void HandleGrabMoved(const std::shared_ptr<Gestures::RelativeGrab> &grab, const Pose &grabPoseOld, const Pose &grabPoseNew);
		};
	}
	}
}
}

#endif
