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
	class OrbitMount;

	//! \brief Widget for moving the Orbit's mounted Entity around.
	class OrbitHandle :
		public Xr::Widgets::Widget
	{
		friend Orbit;
		friend OrbitMount;

		public:
			OrbitHandle
			(
				Orbit *orbit,
				Xr::Geometry::Length minimumRadius, Xr::Geometry::Length maximumRadius,
				Xr::Geometry::Length radius, Xr::Geometry::Length arcLength,
				size_t segmentCount
			);
			virtual ~OrbitHandle();

			Xr::Geometry::Length GetThickness() const;
			Xr::Geometry::Length GetDepth() const;
			void SetRadius(Xr::Geometry::Length radius);
		private:
			Orbit *mOrbit;

			Xr::Geometry::Length mRadiusMin;
			Xr::Geometry::Length mRadiusMax;
			Xr::Geometry::Length mRadius;
			Xr::Geometry::Length mArcLength;

			std::vector<std::unique_ptr<Xr::detail::Parts::Cube>> mSegmentsXZ;
			std::vector<std::unique_ptr<Xr::detail::Parts::Cube>> mSegmentsYZ;

			std::unique_ptr<OrbitMount> mMount;

			boost::signals2::scoped_connection mGrabMovedConnection;
			boost::qvm::quat<double> mGrabInitialOrientation;
			std::optional<boost::qvm::quat<double>> mGrabInitialGrabOrientation;

			virtual bool GetGrabTargetableImpl() const override final;
			virtual void HandleEffectiveStyleChanged(const Xr::Styling::Style &oldStyle, const Xr::Styling::Style &newStyle) override final;
			virtual void HandleGrabStarted(const std::shared_ptr<Xr::Gestures::Grab> &grab) override final;
			virtual void HandleGrabEnded(const std::shared_ptr<Xr::Gestures::Grab> &grab) override final;
			void HandleGrabMoved(const std::shared_ptr<Xr::Gestures::Grab> &grab, const std::optional<Xr::Pose> &newPose);

			void UpdateOrientation();
			bool GetIntersectsTrack(OrbitTrack *track);
			void SnapToTrack(OrbitTrack *track);
	};
}

#endif
