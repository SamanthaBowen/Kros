#ifndef Unicorn_Aux_Geolocation_detail_WgsConstants_hpp
#define Unicorn_Aux_Geolocation_detail_WgsConstants_hpp

namespace Unicorn
{
namespace Aux
{
namespace Geolocation
{
namespace detail
{
namespace WgsConstants
{
	constexpr double SemimajorAxis = 6'378'137;

	// (a - b)/a
	constexpr double Flattening = 1 / 298.257'223'563;

	constexpr double SemiminorAxis = SemimajorAxis * (1.0 - Flattening);
}
}
}
}
}

#endif
