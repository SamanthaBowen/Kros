#ifndef Unicorn_Sdk_Simulator_Mockups_Carousel_CarouselTrack_hpp
#define Unicorn_Sdk_Simulator_Mockups_Carousel_CarouselTrack_hpp

#include <vector>

#include <Unicorn/Xr/Entity.hpp>

namespace Unicorn::Xr::detail::Parts
{
	class Cube;
}

namespace Unicorn::Sdk::Simulator::Mockups::Carousel
{
	enum class AxisPlane
	{
		XZ,
		YZ,
	};
	
	class CarouselTrack :
		public Xr::Entity
	{
		public:
			CarouselTrack(AxisPlane axisPlane, Xr::Geometry::Length radius, size_t segmentCount);
			virtual ~CarouselTrack();
		private:
			AxisPlane mPlane;
			Xr::Geometry::Length mRadius;

			std::vector<std::unique_ptr<Xr::detail::Parts::Cube>> mSegments;
	};
}

#endif
