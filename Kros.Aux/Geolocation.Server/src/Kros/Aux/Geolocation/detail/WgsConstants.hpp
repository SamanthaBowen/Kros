#ifndef Kros_Aux_Geolocation_detail_WgsConstants_hpp
#define Kros_Aux_Geolocation_detail_WgsConstants_hpp

namespace Kros::Aux::Geolocation::detail
{
	// https://epsg.org/ellipsoid_7030/WGS-84.html
	namespace WgsConstants
	{
		// a
		constexpr double SemimajorAxis = 6'378'137;

		// (a - b)/a
		constexpr double Flattening = 1 / 298.257'223'563;

		// b
		constexpr double SemiminorAxis = SemimajorAxis * (1.0 - Flattening);
	}
}

#endif
