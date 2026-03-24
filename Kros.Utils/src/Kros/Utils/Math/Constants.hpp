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

#ifndef Kros_Utils_Math_Constants_hpp
#define Kros_Utils_Math_Constants_hpp

#include <boost/math/constants/constants.hpp>

namespace Kros::Utils::Math
{
	// TODO: Could make a cool type that only casts as needed (e.g. double x = pi * 2.0f does not lose precision of pi).

	/*!
		\brief The mathematical constant π, the ratio of a circle's circumference to its diameter.

		This is also the angle of half a rotation.
	*/
	constexpr double pi = boost::math::constants::pi<double>();

	/*!
		\brief The mathematical constant τ, the ratio of a circle's circumference to its radius, as an alternative to π.

		This is the same as 2π.
		This is also the angle for a full rotation.
	*/
	constexpr double tau = boost::math::constants::two_pi<double>();

	/*!
		\brief τ/2 or tau/2

		This is the same as π.
	*/
	constexpr double half_tau = boost::math::constants::pi<double>();

	/*!
		\brief τ/4 or tau/4

		This is the same as π/2.
	*/
	constexpr double quarter_tau = boost::math::constants::half_pi<double>();
}

#endif
