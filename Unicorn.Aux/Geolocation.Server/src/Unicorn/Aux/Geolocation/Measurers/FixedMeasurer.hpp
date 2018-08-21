#ifndef Unicorn_Aux_Geolocation_Measurers_FixedMeasurer_hpp
#define Unicorn_Aux_Geolocation_Measurers_FixedMeasurer_hpp

#include <memory>

#include "../Measurer.hpp"

namespace Unicorn::Aux::Geolocation
{
	class FixedMeasurer :
		public Measurer
	{
		public:
			FixedMeasurer(const Status &fixedStatus);

			using Measurer::SetStatus;
	};
}

#endif
