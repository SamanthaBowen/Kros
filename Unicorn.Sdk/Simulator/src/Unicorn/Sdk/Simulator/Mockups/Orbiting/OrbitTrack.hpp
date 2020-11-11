#ifndef Unicorn_Sdk_Simulator_Mockups_Orbiting_OrbitTrack_hpp
#define Unicorn_Sdk_Simulator_Mockups_Orbiting_OrbitTrack_hpp

#include <vector>

#include <Unicorn/Xr/Entity.hpp>

namespace Unicorn::Xr::detail::Parts
{
	class Cube;
}

namespace Unicorn::Sdk::Simulator::Mockups::Orbiting
{
	class OrbitHandle;

	enum class AxisPlane
	{
		XZ,
		YZ,
	};

	//! \brief Track within Orbit along which OrbitMounts can snap to.
	class OrbitTrack :
		public Xr::Entity
	{
		friend OrbitHandle;

		public:
			OrbitTrack(AxisPlane axisPlane, Xr::Geometry::Length radius, size_t segmentCount);
			OrbitTrack(AxisPlane axisPlane, Xr::Geometry::Length radius, Xr::Geometry::Length offset, size_t segmentCount);
			virtual ~OrbitTrack();

			Xr::Geometry::Length GetThickness() const;
			void SetRadius(Xr::Geometry::Length radius);
		private:
			AxisPlane mPlane;
			Xr::Geometry::Length mOffset;

			std::vector<std::unique_ptr<Xr::detail::Parts::Cube>> mSegments;
	};
}

#endif
