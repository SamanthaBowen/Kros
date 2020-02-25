#ifndef Unicorn_Xr_Widgets_detail_ButtonBlock_hpp
#define Unicorn_Xr_Widgets_detail_ButtonBlock_hpp

#include <memory>
#include <unordered_map>

#include "Unicorn/Xr/detail/Parts/Cube.hpp"
#include "Unicorn/Xr/Widgets/Widget.hpp"

namespace Unicorn::Xr
{
	namespace Gestures
	{
		class RelativeGrab;
		class RelativePush;
	}

	namespace Widgets::detail
	{
		class ButtonBlock :
			public Widget
		{
			public:
				ButtonBlock();

				virtual bool GetGrabTargetable() const override;
				virtual bool GetPushTargetable() const override;

				Geometry::Length GetMinZ() const;
				void SetMinZ(Geometry::Length minZ);

				Geometry::Length GetMaxZ() const;
				void SetMaxZ(Geometry::Length maxZ);

				void CancelAllGestures();
			protected:
				virtual void HandleEffectiveStyleChanged(const Styling::Style &oldStyle, const Styling::Style &newStyle) override;
			private:
				struct GrabInfo
				{
					std::shared_ptr<Gestures::RelativeGrab> Relative;
					Geometry::Length Travel;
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

				Geometry::Length mMinZ;
				Geometry::Length mMaxZ;

				std::unique_ptr<Xr::detail::Parts::Cube> mCube;
				bool mIsHighlighted;

				std::unordered_map<std::shared_ptr<Gestures::Grab>, GrabInfo> mGrabs;
				std::unordered_map<std::shared_ptr<Gestures::Push>, PushInfo> mPushes;

				virtual void HandleSizeChanged(const Geometry::Size &oldSize, const Geometry::Size &newSize) override;
				void UpdateParts();

				virtual void HandleGrabStarted(const std::shared_ptr<Gestures::Grab> &grab) override;
				virtual void HandleGrabEnded(const std::shared_ptr<Gestures::Grab> &grab) override;
				virtual void HandlePushStarted(const std::shared_ptr<Gestures::Push> &grab) override;
				virtual void HandlePushEnded(const std::shared_ptr<Gestures::Push> &grab) override;

				void HandleGrabMoved(const std::shared_ptr<Gestures::RelativeGrab> &grab, const std::optional<Pose> &grabPoseOld, const std::optional<Pose> &grabPoseNew);

				void HandlePushBoxChanged
				(
					const std::shared_ptr<Gestures::RelativePush> &push,
					const Geometry::Box &pushBoxOld,
					const Geometry::Box &pushBoxNew
				);
		};
	}
}

#endif
