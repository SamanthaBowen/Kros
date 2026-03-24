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

#ifndef Kros_XrUi_Reference_MeasurementUnits_hpp
#define Kros_XrUi_Reference_MeasurementUnits_hpp

#include <boost/units/quantity.hpp>
#include <boost/units/systems/si/length.hpp>

namespace Kros::XrUi::Reference
{
	constexpr const auto m = 1.0 * boost::units::si::meter;	//!< 1 Meter
	constexpr const auto cm = 0.01*m;						//!< 1 Centimeter
	constexpr const auto mm = 0.001*m;						//!< 1 Millimeter

	constexpr const auto inch = 25.4 * mm;					//!< 1 International Inch
	constexpr const auto pt = inch/72.0;					//!< 1 Typographical Point

	constexpr const auto dpi = 1.0/inch;					//!< 1 Dot per Inch
}

#endif
