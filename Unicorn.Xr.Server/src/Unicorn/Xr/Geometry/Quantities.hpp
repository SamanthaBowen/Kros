#ifndef Unicorn_Xr_Geometry_Quantities_hpp
#define Unicorn_Xr_Geometry_Quantities_hpp

#include <boost/qvm/vec.hpp>

#include <boost/units/quantity.hpp>
#include <boost/units/systems/si/length.hpp>
#include <boost/units/systems/si/volume.hpp>

#include <Unicorn/Utils/Math/BoostExtension/units.hpp>

namespace Unicorn::Xr::Geometry
{
	using Length = boost::units::quantity<boost::units::si::length>;
	using Volume = boost::units::quantity<boost::units::si::volume>;

	using Size = boost::qvm::vec<Length, 3>;
}

#endif
