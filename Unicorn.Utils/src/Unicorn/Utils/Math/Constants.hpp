#ifndef Unicorn_Utils_Math_Constants_hpp
#define Unicorn_Utils_Math_Constants_hpp

#include <boost/math/constants/constants.hpp>

namespace Unicorn::Utils::Math
{
	// TODO: Could make a cool type that only casts as needed (e.g. double x = pi * 2.0f does not lose precision of pi).

	constexpr double pi = boost::math::constants::pi<double>();

	// TODO: Document that tau is an alternative to pi. tau = 2pi.
	constexpr double tau = boost::math::constants::two_pi<double>();
	constexpr double half_tau = boost::math::constants::pi<double>();
	constexpr double quarter_tau = boost::math::constants::half_pi<double>();
}

#endif
