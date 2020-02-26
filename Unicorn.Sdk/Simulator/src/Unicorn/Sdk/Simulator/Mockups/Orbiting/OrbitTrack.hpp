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

			void SetRadius(Xr::Geometry::Length radius);
		private:
			AxisPlane mPlane;

			std::vector<std::unique_ptr<Xr::detail::Parts::Cube>> mSegments;
	};
}

#endif
