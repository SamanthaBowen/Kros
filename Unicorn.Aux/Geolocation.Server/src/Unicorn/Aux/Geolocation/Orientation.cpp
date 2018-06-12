#include "Orientation.hpp"

#include "detail/EulerAngle.hpp"

using namespace std;
using namespace boost::units;
using namespace Unicorn::Aux::Geolocation;
using namespace Unicorn::Aux::Geolocation::detail;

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

const EulerAngle &Orientation::GetEuler() const
{
	if (!mEuler)
		mEuler = EulerAngle(mQuat);

	return *mEuler;
}

quantity<degree::plane_angle> Orientation::GetHeading() const
{
	return quantity<degree::plane_angle>(GetEuler().Yaw);
}

quantity<degree::plane_angle> Orientation::GetPitch() const
{
	return quantity<degree::plane_angle>(GetEuler().Pitch);
}

quantity<degree::plane_angle> Orientation::GetRoll() const
{
	return quantity<degree::plane_angle>(GetEuler().Roll);
}
