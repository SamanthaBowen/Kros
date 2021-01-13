#ifndef Kros_Sdk_Simulator_Mockups_Navigator_PathSegment_hpp
#define Kros_Sdk_Simulator_Mockups_Navigator_PathSegment_hpp

#include <Kros/XrUi/MovableEntity.hpp>

#include <Kros/XrUi/detail/Parts/Cube.hpp>
#include <Kros/XrUi/detail/Parts/IsoscelesTriangularPrism.hpp>

namespace Kros::Sdk::Simulator::Mockups::Navigator
{
	//! \brief Mockup geolocation navigation path segment visible in VR overlay.
	class PathSegment :
		public XrUi::MovableEntity
	{
		public:
			PathSegment(XrUi::Geometry::Length length);
		private:
			std::unique_ptr<XrUi::detail::Parts::Cube> mLine;
			std::unique_ptr<XrUi::detail::Parts::IsoscelesTriangularPrism> mArrow;
	};
}

#endif
