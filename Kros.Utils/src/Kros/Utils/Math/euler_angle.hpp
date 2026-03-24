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

#ifndef Kros_Utils_Math_euler_angle_hpp
#define Kros_Utils_Math_euler_angle_hpp

#include <boost/qvm/quat.hpp>

#include <boost/units/quantity.hpp>
#include <boost/units/systems/si/plane_angle.hpp>

namespace Kros::Utils::Math
{
	/*!
		\ingroup Kros_Cpp_Utils
		\brief Represents an euler angle for 3D space, with roll, pitch, and yaw.

		This uses the right-hand convention where positive X is rightwards, positive Y is upwards, and positive Z is backwards.
	*/
	struct euler_angle
	{
		using Angle = boost::units::quantity<boost::units::si::plane_angle>;

		Angle Roll;		//!< The rotation around the local Z axis.
		Angle Pitch;	//!< The rotation around the pre-Roll local X axis.
		Angle Yaw;		//!< The rotation around the parent space's Y axis.

		//! \brief Construct a euler angle with 0 roll, pitch, and yaw.
		constexpr euler_angle();

		//! \brief Construct or implicitly cast from a rotation quaternion.
		euler_angle(boost::qvm::quat<double> q);

		//! \brief Implicitly cast to a rotation quaternion.
		operator boost::qvm::quat<double>() const;
	};

	inline constexpr euler_angle::euler_angle() :
		Roll(Angle::from_value(0)),
		Pitch(Angle::from_value(0)),
		Yaw(Angle::from_value(0))
	{
	}
}

#endif
