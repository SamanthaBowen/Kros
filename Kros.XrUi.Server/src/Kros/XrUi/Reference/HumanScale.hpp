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

#ifndef Kros_XrUi_Reference_HumanScale_hpp
#define Kros_XrUi_Reference_HumanScale_hpp

#include "MeasurementUnits.hpp"

namespace Kros::XrUi::Reference
{
	/*!
		\brief Reference information about average human metrics.
		
		Unless otherwise specified, all values are measured by United States (US) National Aeronautics and Space Administration (NASA).

		US NASA values can be found at https://msis.jsc.nasa.gov/sections/section03.htm.
	*/
	namespace Human
	{
		/*
			NOTE: This is data on humans from the United States.
			The authors of Kros acknowledges that other countries exist
			and that those countries contain humans too.
		*/

		/*
			Data from CDC and NASA are "work[s] of the United States Government", so they
			are in the public domain.
		*/

		/*!
			\brief %Reference information about average human height, measured by
			United States (US) CDC (Centers for Disease Control) and
			US NASA.

			US CDC values can be found at https://www.cdc.gov/nchs/fastats/body-measurements.htm.
			US NASA values can be found at https://msis.jsc.nasa.gov/sections/section03.htm.
		*/
		namespace Height
		{
			// US CDC
			constexpr auto cFemaleMean = 162.1*cm;				//!< Mean Average Height of Women measured by US CDC.
			constexpr auto cMaleMean = 175.9*cm;				//!< Mean Average Height of Men measured by US CDC
			constexpr auto cMean = (cFemaleMean + cMaleMean)/2;	//!< Average of female and male US CDC means.

			// US NASA
			constexpr auto cFemale5p = 148.9*cm;	//!< 5-percentile Height of Women measured by US NASA
			constexpr auto cFemale50p = 157.0*cm;	//!< 50-percentile Height of Women measured by US NASA
			constexpr auto cFemale95p = 165.1*cm;	//!< 95-percentile Height of Women measured by US NASA
			constexpr auto cMale5p = 169.7*cm;		//!< 5-percentile Height of Men measured by US NASA
			constexpr auto cMale50p = 179.9*cm;		//!< 50-percentile Height of Men measured by US NASA
			constexpr auto cMale95p = 190.1*cm;		//!< 95-percentile Height of Men measured by US NASA
		}

		// https://msis.jsc.nasa.gov/sections/section03.htm

		//! \brief %Reference metrics about the human head.
		namespace Head
		{
			//! \brief The width between the left and right sides of the human head.
			namespace Breadth
			{
				constexpr auto cFemale5p	= 14.4*cm;
				constexpr auto cFemale50p	= 15.6*cm;
				constexpr auto cFemale95p	= 16.8*cm;
				constexpr auto cMale5p		= 14.8*cm;
				constexpr auto cMale50p		= 15.7*cm;
				constexpr auto cMale95p		= 16.5*cm;
				constexpr auto cRoughAvg = (cFemale50p + cMale50p)/2;	//!< Average of 50-percentile value of women and 50-percentile of men.
			}

			//! \brief The length between the front and back of the human head.
			namespace Length
			{
				constexpr auto cFemale50p = 18.2*cm;
				constexpr auto cFemale95p = 19.6*cm;
				constexpr auto cMale5p = 18.8*cm;
				constexpr auto cMale50p = 20.0*cm;
				constexpr auto cRoughAvg = (cFemale95p + cMale5p)/2;	//!< Average of 95-percentile value of women and 5-percentile of men.
			}
		}

		/*!
			\brief %Reference information about average human shoulder-to-shoulder-breadth, measured by US NASA.

			US NASA values can be found at https://msis.jsc.nasa.gov/sections/section03.htm.
		*/
		namespace ShoulderToShoulderBreadth
		{
			constexpr auto cFemale5p = 35.6*cm;
			constexpr auto cFemale50p = 38.9*cm;
			constexpr auto cFemale95p = 42.1*cm;
			constexpr auto cMale5p = 44.6*cm;
			constexpr auto cMale50p = 48.9*cm;
			constexpr auto cMale95p = 53.2*cm;
			constexpr auto cRoughAvg = (cFemale95p + cMale5p)/2;	//!< Average of 95-percentile value of women and 5-percentile of men.
		}

		//! \brief Depth from the front of the chest to the back of the body.
		namespace BustDepth
		{
			constexpr auto cFemale5p = 17.4*cm;
			constexpr auto cFemale50p = 20.5*cm;
			constexpr auto cFemale95p = 23.6*cm;
			constexpr auto cMale5p = 21.8*cm;
			constexpr auto cMale50p = 25.0*cm;
			constexpr auto cMale95p = 28.2*cm;
			constexpr auto cRoughAvg = (cFemale95p + cMale5p)/2;	//!< Average of 95-percentile value of women and 5-percentile of men.
		}

		//! \brief %Reference information about average human length from the bottom of the neck to the waist.
		namespace BackWaistLength
		{
			constexpr auto cFemale5p	= 35.2*cm;
			constexpr auto cFemale50p	= 38.1*cm;
			constexpr auto cFemale95p	= 41.0*cm;
			constexpr auto cMale5p		= 43.7*cm;
			constexpr auto cMale50p		= 47.6*cm;
			constexpr auto cMale95p		= 51.6*cm;
			constexpr auto cRoughAvg = (cFemale95p + cMale5p)/2;	//!< Average of 95-percentile value of women and 5-percentile of men.
		}

		//! \brief %Reference metrics about the human hip.
		namespace Hip
		{
			//! \brief Breadth from the left and right sides of the hip.
			namespace Breadth
			{
				constexpr auto cFemale5p = 30.5*cm;
				constexpr auto cFemale50p = 32.9*cm;
				constexpr auto cFemale95p = 35.3*cm;
				constexpr auto cMale5p = 32.7*cm;
				constexpr auto cMale50p = 35.8*cm;
				constexpr auto cMale95p = 39.0*cm;
			}
		}

		//! \brief Maximum reach from the back of the body to the tip of a thumb.
		namespace ThumbTipReach
		{
			constexpr auto cFemale5p = 65.2*cm;
			constexpr auto cFemale50p = 71.6*cm;
			constexpr auto cMale50p = 81.6*cm;
			constexpr auto cMale95p = 88.2*cm;
			constexpr auto cRoughAvg = (cFemale50p + cMale50p)/2;	//!< Average of 50-percentile value of women and 50-percentile of men.
		}
	}
}

#endif
