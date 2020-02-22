#ifndef Unicorn_Sdk_Simulator_Mockups_Carousel_CarouselHandle_hpp
#define Unicorn_Sdk_Simulator_Mockups_Carousel_CarouselHandle_hpp

#include <vector>

#include <Unicorn/Xr/Entity.hpp>

namespace Unicorn::Xr::detail::Parts
{
	class Cube;
}

namespace Unicorn::Sdk::Simulator::Mockups::Carousel
{
	class CarouselHandle :
		public Xr::Entity
	{
		public:
			CarouselHandle(Xr::Geometry::Length radius, boost::units::quantity<boost::units::si::plane_angle> arc, size_t segmentCount);
			virtual ~CarouselHandle();
		private:
			std::vector<std::unique_ptr<Xr::detail::Parts::Cube>> mSegmentsXZ;
			std::vector<std::unique_ptr<Xr::detail::Parts::Cube>> mSegmentsYZ;
	};
}

#endif
