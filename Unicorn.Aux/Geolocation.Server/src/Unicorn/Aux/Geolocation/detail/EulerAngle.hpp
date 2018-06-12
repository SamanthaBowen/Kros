#ifndef Unicorn_Aux_Geolocation_EulerAngle_hpp
#define Unicorn_Aux_Geolocation_EulerAngle_hpp

#include <boost/qvm/quat.hpp>

#include <boost/units/quantity.hpp>
#include <boost/units/systems/si/plane_angle.hpp>

namespace Unicorn
{
namespace Aux
{
namespace Geolocation
{
namespace detail
{
	struct EulerAngle
	{
		using Angle = boost::units::quantity<boost::units::si::plane_angle>;

		Angle Roll;
		Angle Pitch;
		Angle Yaw;

		EulerAngle(const boost::qvm::quat<double> &quat);

		operator boost::qvm::quat<double>() const;
	};
}
}
}
}

#endif
