#ifndef Unicorn_Xr_Input_Components_Skeleton_hpp
#define Unicorn_Xr_Input_Components_Skeleton_hpp

#include <optional>
#include <Unicorn/Aux/Input/Component.hpp>

#include "Unicorn/Xr/Geometry/Quantities.hpp"
#include "Unicorn/Xr/Geometry/Space.hpp"

namespace Unicorn::Xr::Input::Components::Skeleton
{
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
