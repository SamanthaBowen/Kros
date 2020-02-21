#include "Orientation.hpp"

#include <Unicorn/Utils/Math/Constants.hpp>

using namespace std;
using namespace boost::units;
using namespace Unicorn::Utils::Math;
using namespace Unicorn::Aux::Geolocation;

namespace
{
	quantity<si::plane_angle> AdjustHeading(quantity<si::plane_angle> heading)
	{
		double headingInRadians = heading.value();

		if (headingInRadians == 0.0)
			headingInRadians = 0.0;
		else if (headingInRadians < 0.0)
			headingInRadians += tau;

		return quantity<si::plane_angle>::from_value(headingInRadians);
	}
}

Orientation::Orientation
(
	quantity<degree::plane_angle> heading,
	quantity<degree::plane_angle> pitch,
	quantity<degree::plane_angle> roll
)
{
	mEuler->Roll = quantity<si::plane_angle>(roll);
	mEuler->Pitch = quantity<si::plane_angle>(pitch);
	mEuler->Yaw = quantity<si::plane_angle>(heading);

	mQuat = *mEuler;
}

const euler_angle &Orientation::GetEuler() const
{
	if (!mEuler)
		mEuler = euler_angle(mQuat);

	return *mEuler;
}

quantity<degree::plane_angle> Orientation::GetHeading() const
{
	return quantity<degree::plane_angle>(AdjustHeading(-GetEuler().Yaw));
}

quantity<degree::plane_angle> Orientation::GetPitch() const
{
	return quantity<degree::plane_angle>(GetEuler().Pitch);
}

quantity<degree::plane_angle> Orientation::GetRoll() const
{
	return quantity<degree::plane_angle>(-GetEuler().Roll);
}
