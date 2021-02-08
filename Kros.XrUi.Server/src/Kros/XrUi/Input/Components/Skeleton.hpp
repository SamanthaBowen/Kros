#ifndef Kros_XrUi_Input_Components_Skeleton_hpp
#define Kros_XrUi_Input_Components_Skeleton_hpp

#include <optional>
#include <Kros/Aux/Input/Component.hpp>

#include "Kros/XrUi/Geometry/Quantities.hpp"
#include "Kros/XrUi/Geometry/Space.hpp"

namespace Kros::XrUi::Input::Components::Skeleton
{
	namespace HandSurface
	{
		extern Aux::Input::Component<Geometry::Space> Center;
	}

	namespace Site
	{
		extern Aux::Input::Component<Geometry::Space> Space;
	}

	namespace Joint
	{
		using Site::Space;

		extern Aux::Input::VariableComponent<const boost::qvm::quat<double>> Bend;
	}

	namespace Bone
	{
		extern Aux::Input::Component<Geometry::Space> Midpoint;
		extern Aux::Input::VariableComponent<const Geometry::Length> Length;
	}
}

#endif
