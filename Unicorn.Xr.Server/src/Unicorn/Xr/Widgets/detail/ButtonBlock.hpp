#ifndef Unicorn_Xr_Widgets_detail_ButtonBlock_hpp
#define Unicorn_Xr_Widgets_detail_ButtonBlock_hpp

#include <memory>
#include <unordered_map>

#include "../Widget.hpp"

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
		class RelativePush;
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

				struct PushInfo
				{
					std::shared_ptr<Gestures::RelativePush> Relative;
					boost::signals2::scoped_connection BoxChangedConnection;
					boost::signals2::scoped_connection UnmadeConnection;

					PushInfo
					(
						const std::shared_ptr<Gestures::RelativePush> &relative,
						boost::signals2::connection &&boxChangedConnection,
						boost::signals2::connection &&unmadeConnection
					);
				};

				double mMinZ;
				double mMaxZ;

				std::shared_ptr<Xr::detail::Parts::Cube> mCube;
				bool mIsHighlighted;

				std::unordered_map<std::shared_ptr<Gestures::Grab>, GrabInfo> mGrabs;
				std::unordered_map<std::shared_ptr<Gestures::Push>, PushInfo> mPushes;

				virtual void HandleSizeChanged(const boost::qvm::vec<double, 3> &oldSize, const boost::qvm::vec<double, 3> &newSize) override;
				void UpdateParts();

				virtual void HandleGrabStarted(const std::shared_ptr<Gestures::Grab> &grab) override;
				virtual void HandleGrabEnded(const std::shared_ptr<Gestures::Grab> &grab) override;
				virtual void HandlePushStarted(const std::shared_ptr<Gestures::Push> &grab) override;
				virtual void HandlePushEnded(const std::shared_ptr<Gestures::Push> &grab) override;

				void HandleGrabMoved(const std::shared_ptr<Gestures::RelativeGrab> &grab, const Pose &grabPoseOld, const Pose &grabPoseNew);

				void HandlePushBoxChanged
				(
					const std::shared_ptr<Gestures::RelativePush> &push,
					const Geometry::Box &pushBoxOld,
					const Geometry::Box &pushBoxNew
				);
		};
	}
	}
}
}

#endif
