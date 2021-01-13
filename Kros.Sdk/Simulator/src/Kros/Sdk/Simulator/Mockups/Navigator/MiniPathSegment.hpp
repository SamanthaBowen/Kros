#ifndef Kros_Sdk_Simulator_Mockups_Navigator_MiniPathSegment_hpp
#define Kros_Sdk_Simulator_Mockups_Navigator_MiniPathSegment_hpp

#include <Kros/XrUi/MovableEntity.hpp>

#include "Kros/XrUi/detail/Parts/Cube.hpp"
#include "Kros/XrUi/detail/Parts/IsoscelesTriangularPrism.hpp"

namespace Kros::Sdk::Simulator::Mockups::Navigator
{
	//! \brief Mockup geolocation navigation path segment on a Minimap.
	class MiniPathSegment :
		public XrUi::MovableEntity
	{
		public:
			MiniPathSegment(XrUi::Geometry::Length length);
		private:
			std::unique_ptr<XrUi::detail::Parts::Cube> mLine;
			std::unique_ptr<XrUi::detail::Parts::IsoscelesTriangularPrism> mArrow;
	};
}

#endif
