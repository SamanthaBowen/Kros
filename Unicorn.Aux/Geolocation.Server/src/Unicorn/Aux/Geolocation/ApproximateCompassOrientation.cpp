#include "ApproximateCompassOrientation.hpp"

#include <boost/qvm/mat_access.hpp>

using namespace std;

using namespace boost::qvm;
using namespace boost::units;
using namespace boost::units::si;

using namespace Unicorn::Utils::Math;
using namespace Unicorn::Aux::Geolocation;

const euler_angle &ApproximateCompassOrientation::GetMeanEuler() const
{
	if (!mMeanEuler)
		mMeanEuler = euler_angle(mMean);

	return *mMeanEuler;
}

quantity<degree::plane_angle> ApproximateCompassOrientation::GetHeading() const
{
	return quantity<degree::plane_angle>(GetMeanEuler().Yaw);
}

quantity<degree::plane_angle> ApproximateCompassOrientation::GetPitch() const
{
	return quantity<degree::plane_angle>(GetMeanEuler().Pitch);
}

quantity<degree::plane_angle> ApproximateCompassOrientation::GetRoll() const
{
	return quantity<degree::plane_angle>(GetMeanEuler().Roll);
}

quantity<degree::plane_angle> ApproximateCompassOrientation::GetHeadingError() const
{
	return quantity<degree::plane_angle>(A00(mVarianceInRadiansSq) * radians);
}

quantity<degree::plane_angle> ApproximateCompassOrientation::GetPitchError() const
{
	return quantity<degree::plane_angle>(A11(mVarianceInRadiansSq) * radians);
}

quantity<degree::plane_angle> ApproximateCompassOrientation::GetRollError() const
{
	return quantity<degree::plane_angle>(A22(mVarianceInRadiansSq) * radians);
}
