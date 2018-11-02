#ifndef Unicorn_Sdk_Simulator_Mockups_Navigator_Compass_hpp
#define Unicorn_Sdk_Simulator_Mockups_Navigator_Compass_hpp

#include <Unicorn/Aux/Geolocation/Location.hpp>

#include <Unicorn/Xr/Widgets/Widget.hpp>

namespace Unicorn::Xr::Geolocation
{
	class Earth;
}

namespace Unicorn::Sdk::Simulator::Mockups::Navigator
{
	class Compass :
		public Xr::Widgets::Widget
	{
		public:
			Compass(const std::shared_ptr<Xr::Geolocation::Earth> &earth);
			Compass(const std::shared_ptr<Xr::Geolocation::Earth> &earth, std::shared_ptr<Xr::Widgets::Widget> affixedWidget);

			Compass
			(
				const std::shared_ptr<Xr::Geolocation::Earth> &earth,
				const Aux::Geolocation::Location &target,
				std::shared_ptr<Xr::Widgets::Widget> affixedWidget
			);
		private:
			std::shared_ptr<Xr::Geolocation::Earth> mEarth;
			Aux::Geolocation::Location mTarget;
			mutable std::optional<Xr::Pose> mTargetPoseCache;
			std::shared_ptr<Xr::Widgets::Widget> mAffixedEntity; // TODO: Switch to unique_ptr.

			boost::signals2::scoped_connection mEarthMovedConnection;

			Xr::Pose GetTargetPose() const;

			virtual void HandleSizeChanged(const Xr::Geometry::Size &oldSize, const Xr::Geometry::Size &newSize) override;
			void HandleEarthMoved(const Xr::Pose &newPose);
	};
}

#endif
