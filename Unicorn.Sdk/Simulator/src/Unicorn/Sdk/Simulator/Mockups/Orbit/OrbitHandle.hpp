#ifndef Unicorn_Sdk_Simulator_Mockups_Orbit_OrbitHandle_hpp
#define Unicorn_Sdk_Simulator_Mockups_Orbit_OrbitHandle_hpp

#include <vector>

#include <Unicorn/Xr/Widgets/Widget.hpp>

namespace Unicorn::Xr::detail::Parts
{
	class Cube;
}

namespace Unicorn::Sdk::Simulator::Mockups::Orbit
{
	class OrbitHandle :
		public Xr::Widgets::Widget
	{
		public:
			OrbitHandle(Xr::Geometry::Length radius, boost::units::quantity<boost::units::si::plane_angle> arc, size_t segmentCount);
			virtual ~OrbitHandle();
		private:
			std::vector<std::unique_ptr<Xr::detail::Parts::Cube>> mSegmentsXZ;
			std::vector<std::unique_ptr<Xr::detail::Parts::Cube>> mSegmentsYZ;

			boost::signals2::scoped_connection mGrabMovedConnection;

			virtual bool GetGrabTargetable() const override final;
			virtual void HandleEffectiveStyleChanged(const Xr::Styling::Style &oldStyle, const Xr::Styling::Style &newStyle) override final;
			virtual void HandleGrabStarted(const std::shared_ptr<Xr::Gestures::Grab> &grab) override final;
			virtual void HandleGrabEnded(const std::shared_ptr<Xr::Gestures::Grab> &grab) override final;
			void HandleGrabMoved(const std::shared_ptr<Xr::Gestures::Grab> &grab, const Xr::Pose &offset);
	};
}

#endif
