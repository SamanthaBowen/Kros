#ifndef Unicorn_Sdk_Simulator_Mockups_Orbiting_OrbitHandle_hpp
#define Unicorn_Sdk_Simulator_Mockups_Orbiting_OrbitHandle_hpp

#include <vector>

#include <Unicorn/Xr/Widgets/Widget.hpp>

namespace Unicorn::Xr::detail::Parts
{
	class Cube;
}

namespace Unicorn::Sdk::Simulator::Mockups::Orbiting
{
	class Orbit;
	class OrbitTrack;

	class OrbitHandle :
		public Xr::Widgets::Widget
	{
		public:
			OrbitHandle(Orbit *orbit, Xr::Geometry::Length radius, boost::units::quantity<boost::units::si::plane_angle> arc, size_t segmentCount);
			virtual ~OrbitHandle();

			Xr::Geometry::Length GetThickness() const;
			void SetRadius(Xr::Geometry::Length radius);
		private:
			Orbit *mOrbit;

			boost::units::quantity<boost::units::si::plane_angle> mArc;

			std::vector<std::unique_ptr<Xr::detail::Parts::Cube>> mSegmentsXZ;
			std::vector<std::unique_ptr<Xr::detail::Parts::Cube>> mSegmentsYZ;

			boost::signals2::scoped_connection mGrabMovedConnection;
			boost::qvm::quat<double> mGrabInitialOrientation;
			std::optional<boost::qvm::quat<double>> mGrabInitialGrabOrientation;

			virtual bool GetGrabTargetable() const override final;
			virtual void HandleEffectiveStyleChanged(const Xr::Styling::Style &oldStyle, const Xr::Styling::Style &newStyle) override final;
			virtual void HandleGrabStarted(const std::shared_ptr<Xr::Gestures::Grab> &grab) override final;
			virtual void HandleGrabEnded(const std::shared_ptr<Xr::Gestures::Grab> &grab) override final;
			void HandleGrabMoved(const std::shared_ptr<Xr::Gestures::Grab> &grab, const std::optional<Xr::Pose> &newPose);

			void UpdateOrientation();
			void SnapToTrack(OrbitTrack *track);
	};
}

#endif
