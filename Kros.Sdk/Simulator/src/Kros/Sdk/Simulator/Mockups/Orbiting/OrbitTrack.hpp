#ifndef Kros_Sdk_Simulator_Mockups_Orbiting_OrbitTrack_hpp
#define Kros_Sdk_Simulator_Mockups_Orbiting_OrbitTrack_hpp

#include <vector>

#include <Kros/XrUi/Entity.hpp>

namespace Kros::XrUi::detail::Parts
{
	class Cube;
}

namespace Kros::Sdk::Simulator::Mockups::Orbiting
{
	class OrbitHandle;

	enum class AxisPlane
	{
		XZ,
		YZ,
	};

	//! \brief Track within Orbit along which OrbitMounts can snap to.
	class OrbitTrack :
		public XrUi::Entity
	{
		friend OrbitHandle;

		public:
			OrbitTrack(AxisPlane axisPlane, XrUi::Geometry::Length radius, size_t segmentCount);
			OrbitTrack(AxisPlane axisPlane, XrUi::Geometry::Length radius, XrUi::Geometry::Length offset, size_t segmentCount);
			virtual ~OrbitTrack();

			XrUi::Geometry::Length GetThickness() const;
			void SetRadius(XrUi::Geometry::Length radius);
		private:
			AxisPlane mPlane;
			XrUi::Geometry::Length mOffset;

			std::vector<std::unique_ptr<XrUi::detail::Parts::Cube>> mSegments;
	};
}

#endif
