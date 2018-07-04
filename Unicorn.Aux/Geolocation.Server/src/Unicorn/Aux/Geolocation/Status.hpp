#ifndef Unicorn_Aux_Geolocation_Status_hpp
#define Unicorn_Aux_Geolocation_Status_hpp

#include "ApproximateLocation.hpp"
#include "ApproximateOrientation.hpp"

namespace Unicorn
{
namespace Aux
{
namespace Geolocation
{
	struct Status
	{
		std::optional<ApproximateLocation> Location;
		std::optional<ApproximateOrientation> Orientation;
	};
}
}
}

#endif
