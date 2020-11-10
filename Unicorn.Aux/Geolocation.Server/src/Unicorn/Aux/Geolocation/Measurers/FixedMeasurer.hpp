#ifndef Unicorn_Aux_Geolocation_Measurers_FixedMeasurer_hpp
#define Unicorn_Aux_Geolocation_Measurers_FixedMeasurer_hpp

#include <memory>

#include "../Measurer.hpp"

namespace Unicorn::Aux::Geolocation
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
