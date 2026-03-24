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

#ifndef Kros_Utils_Geometry_BoostExtension_units_hpp
#define Kros_Utils_Geometry_BoostExtension_units_hpp

// TODO: Document that is allows boost::units::quantities to be operating on with slightly different scalars.

#include <type_traits>
#include <boost/units/quantity.hpp>

// HACK: hacky
namespace boost::units
{
	template <typename Unit, typename Y, typename S>
	constexpr auto operator *(S s, const boost::units::quantity<Unit, Y> &q)
	{
		return std::enable_if_t<std::is_convertible_v<S, Y>, Y>(s) * q;
	}

	template <typename Unit, typename Y, typename S>
	constexpr auto operator /(const boost::units::quantity<Unit, Y> &q, S s)
	{
		return q / std::enable_if_t<std::is_convertible_v<S, Y>, Y>(s);
	}
}

#endif
