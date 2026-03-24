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

#ifndef Kros_Aux_Geolocation_Measurers_FixedMeasurer_hpp
#define Kros_Aux_Geolocation_Measurers_FixedMeasurer_hpp

#include <memory>

#include "../Measurer.hpp"

namespace Kros::Aux::Geolocation
{
	/*!
		\brief A Measurer that returns a manually set Geolocation mesurement.

		This is the coordinate system used by the United States' GPS (Global Positioning System).
	*/
	class FixedMeasurer :
		public Measurer
	{
		public:
			FixedMeasurer(const Status &fixedStatus);

			using Measurer::SetStatus;
	};
}

#endif
