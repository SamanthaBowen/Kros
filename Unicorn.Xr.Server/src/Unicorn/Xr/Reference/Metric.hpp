#ifndef Unicorn_Xr_Reference_Metric_hpp
#define Unicorn_Xr_Reference_Metric_hpp

#include <boost/units/quantity.hpp>
#include <boost/units/systems/si/length.hpp>

namespace Unicorn::Xr::Reference
{
	constexpr auto m = 1.0 * boost::units::si::meter;	//!< 1 Meter
	constexpr auto cm = 0.01*m;							//!< 1 Centimeter
	constexpr auto mm = 0.001*m;						//!< 1 Millimeter
}

#endif
