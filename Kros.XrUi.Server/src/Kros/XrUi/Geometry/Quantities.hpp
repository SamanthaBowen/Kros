#ifndef Kros_XrUi_Geometry_Quantities_hpp
#define Kros_XrUi_Geometry_Quantities_hpp

#include <boost/qvm/vec.hpp>

#include <boost/units/quantity.hpp>
#include <boost/units/systems/si/length.hpp>
#include <boost/units/systems/si/velocity.hpp>
#include <boost/units/systems/si/acceleration.hpp>
#include <boost/units/systems/si/angular_velocity.hpp>
#include <boost/units/systems/si/angular_acceleration.hpp>
#include <boost/units/systems/si/volume.hpp>

#include <Kros/Utils/Geometry/BoostExtension/units.hpp>

namespace Kros::XrUi::Geometry
{
	using Length = boost::units::quantity<boost::units::si::length>;
	using Velocity = boost::units::quantity<boost::units::si::velocity>;
	using Acceleration = boost::units::quantity<boost::units::si::acceleration>;
	using AngularVelocity = boost::units::quantity<boost::units::si::angular_velocity>;
	using AngularAcceleration = boost::units::quantity<boost::units::si::angular_acceleration>;
	using Volume = boost::units::quantity<boost::units::si::volume>;

	using Size = boost::qvm::vec<Length, 3>;
}

#endif
