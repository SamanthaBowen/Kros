/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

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
