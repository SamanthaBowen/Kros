#ifndef Unicorn_Utils_Geometry_BoostExtension_units_hpp
#define Unicorn_Utils_Geometry_BoostExtension_units_hpp

// TODO: Document that is allows boost::units::quantities to be operating on with slightly different scalars.

#include <type_traits>
#include <boost/units/quantity.hpp>

// HACK: hacky
namespace boost::units
{
	template <typename Unit, typename Y, typename S>
	constexpr auto operator *(S s, const boost::units::quantity<Unit, Y> &q)
	{
		return std::enable_if_t<std::is_convertible_v<S, Y>, Y>(s) * q;
	}

	template <typename Unit, typename Y, typename S>
	constexpr auto operator /(const boost::units::quantity<Unit, Y> &q, S s)
	{
		return q / std::enable_if_t<std::is_convertible_v<S, Y>, Y>(s);
	}
}

#endif
