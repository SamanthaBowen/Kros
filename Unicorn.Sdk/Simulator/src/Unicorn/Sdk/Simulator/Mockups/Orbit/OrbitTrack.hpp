#ifndef Unicorn_Sdk_Simulator_Mockups_Orbit_OrbitTrack_hpp
#define Unicorn_Sdk_Simulator_Mockups_Orbit_OrbitTrack_hpp

#include <vector>

#include <Unicorn/Xr/Entity.hpp>

namespace Unicorn::Xr::detail::Parts
{
	class Cube;
}

namespace Unicorn::Sdk::Simulator::Mockups::Orbit
{
	enum class AxisPlane
	{
		XZ,
		YZ,
	};
	
	class OrbitTrack :
		public Xr::Entity
	{
		public:
			OrbitTrack(AxisPlane axisPlane, Xr::Geometry::Length radius, size_t segmentCount);
			virtual ~OrbitTrack();
		private:
			AxisPlane mPlane;
			Xr::Geometry::Length mRadius;

			std::vector<std::unique_ptr<Xr::detail::Parts::Cube>> mSegments;
	};
}

#endif
