#ifndef Unicorn_Aux_Geolocation_EulerAngle_hpp
#define Unicorn_Aux_Geolocation_EulerAngle_hpp

#include <boost/qvm/quat.hpp>

#include <boost/units/quantity.hpp>
#include <boost/units/systems/si/plane_angle.hpp>

namespace Unicorn::Aux::Geolocation::detail
{
	struct EulerAngle
	{
		using Angle = boost::units::quantity<boost::units::si::plane_angle>;

		Angle Roll;
		Angle Pitch;

		// TODO: Document forward=0°, right=90°, range=[0°, 360°)
		Angle Yaw;

		// TODO: Document that this assumes...
		// X = Right
		// Y = Up
		// Z = Backward
		EulerAngle(const boost::qvm::quat<double> &quat);

		operator boost::qvm::quat<double>() const;
	};
}

#endif
