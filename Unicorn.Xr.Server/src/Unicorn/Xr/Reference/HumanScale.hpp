#ifndef Unicorn_Xr_Reference_HumanScale_hpp
#define Unicorn_Xr_Reference_HumanScale_hpp

#include "Metric.hpp"

namespace Unicorn::Xr::Reference
{
	namespace Human
	{
		/*
			NOTE: This is data on humans from the United States.
			The authors of Unicorn acknowledges that other countries exist
			and that those countries contain humans too.
		*/

		/*
			Data from CDC and NASA are "work[s] of the United States Government", so they
			are in the public domain.
		*/

		namespace Height
		{
			// https://www.cdc.gov/nchs/fastats/body-measurements.htm
			constexpr auto cFemaleMean = 162.1*cm;
			constexpr auto cMaleMean = 175.9*cm;
			constexpr auto cMean = (cFemaleMean + cMaleMean)/2;

			// https://msis.jsc.nasa.gov/sections/section03.htm
			constexpr auto cFemale5p = 148.9*cm;
			constexpr auto cFemale50p = 157.0*cm;
			constexpr auto cFemale95p = 165.1*cm;
			constexpr auto cMale5p = 169.7*cm;
			constexpr auto cMale50p = 179.9*cm;
			constexpr auto cMale95p = 190.1*cm;
		}

		// https://msis.jsc.nasa.gov/sections/section03.htm

		namespace Head
		{
			namespace Breadth
			{
				constexpr auto cFemale5p	= 14.4*cm;
				constexpr auto cFemale50p	= 15.6*cm;
				constexpr auto cFemale95p	= 16.8*cm;
				constexpr auto cMale5p		= 14.8*cm;
				constexpr auto cMale50p		= 15.7*cm;
				constexpr auto cMale95p		= 16.5*cm;
				constexpr auto cRoughAvg = (cFemale50p + cMale50p)/2;
			}

			namespace Length
			{
				constexpr auto cFemale50p = 18.2*cm;
				constexpr auto cFemale95p = 19.6*cm;
				constexpr auto cMale5p = 18.8*cm;
				constexpr auto cMale50p = 20.0*cm;
				constexpr auto cRoughAvg = (cFemale95p + cMale5p)/2;
			}
		}

		namespace ShoulderToShoulderBreadth
		{
			constexpr auto cFemale5p = 35.6*cm;
			constexpr auto cFemale50p = 38.9*cm;
			constexpr auto cFemale95p = 42.1*cm;
			constexpr auto cMale5p = 44.6*cm;
			constexpr auto cMale50p = 48.9*cm;
			constexpr auto cMale95p = 53.2*cm;
			constexpr auto cRoughAvg = (cFemale95p + cMale5p)/2;
		}

		namespace BustDepth
		{
			constexpr auto cFemale5p = 17.4*cm;
			constexpr auto cFemale50p = 20.5*cm;
			constexpr auto cFemale95p = 23.6*cm;
			constexpr auto cMale5p = 21.8*cm;
			constexpr auto cMale50p = 25.0*cm;
			constexpr auto cMale95p = 28.2*cm;
			constexpr auto cRoughAvg = (cFemale95p + cMale5p)/2;
		}

		// NOTE: My understanding is that this is the length from the neck to the waist.
		namespace BackWaistLength
		{
			constexpr auto cFemale5p	= 35.2*cm;
			constexpr auto cFemale50p	= 38.1*cm;
			constexpr auto cFemale95p	= 41.0*cm;
			constexpr auto cMale5p		= 43.7*cm;
			constexpr auto cMale50p		= 47.6*cm;
			constexpr auto cMale95p		= 51.6*cm;
			constexpr auto cRoughAvg = (cFemale95p + cMale5p)/2;
		}

		namespace Hip
		{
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

		namespace ThumbTipReach
		{
			constexpr auto cFemale5p = 65.2*cm;
			constexpr auto cFemale50p = 71.6*cm;
			constexpr auto cMale50p = 81.6*cm;
			constexpr auto cMale95p = 88.2*cm;
			constexpr auto cRoughAvg = (cFemale50p + cMale50p)/2;
		}
	}
}

#endif
