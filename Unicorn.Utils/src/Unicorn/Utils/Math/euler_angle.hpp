#ifndef Unicorn_Utils_Math_euler_angle_hpp
#define Unicorn_Utils_Math_euler_angle_hpp

#include <boost/qvm/quat.hpp>

#include <boost/units/quantity.hpp>
#include <boost/units/systems/si/plane_angle.hpp>

namespace Unicorn::Utils::Math
{
	struct euler_angle
	{
		using Angle = boost::units::quantity<boost::units::si::plane_angle>;

		Angle Roll;
		Angle Pitch;
		Angle Yaw;

		constexpr euler_angle();

		// TODO: Document that this assumes...
		// X = Right
		// Y = Up
		// Z = Backward
		euler_angle(const boost::qvm::quat<double> &q);

		operator boost::qvm::quat<double>() const;
	};

	inline constexpr euler_angle::euler_angle() :
		Roll(Angle::from_value(0)),
		Pitch(Angle::from_value(0)),
		Yaw(Angle::from_value(0))
	{
	}
}

#endif
