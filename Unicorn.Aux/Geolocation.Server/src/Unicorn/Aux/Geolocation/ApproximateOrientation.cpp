#include "ApproximateOrientation.hpp"

#include <boost/qvm/mat_access.hpp>

using namespace std;

using namespace boost::qvm;
using namespace boost::units;
using namespace boost::units::si;

using namespace Unicorn::Aux::Geolocation;
using namespace Unicorn::Aux::Geolocation::detail;

const EulerAngle &ApproximateOrientation::GetMeanEuler() const
{
	if (!mMeanEuler)
		mMeanEuler = EulerAngle(mMean);

	return *mMeanEuler;
}

quantity<degree::plane_angle> ApproximateOrientation::GetHeading() const
{
	return quantity<degree::plane_angle>(GetMeanEuler().Yaw);
}

quantity<degree::plane_angle> ApproximateOrientation::GetPitch() const
{
	return quantity<degree::plane_angle>(GetMeanEuler().Pitch);
}

quantity<degree::plane_angle> ApproximateOrientation::GetRoll() const
{
	return quantity<degree::plane_angle>(GetMeanEuler().Roll);
}

quantity<degree::plane_angle> ApproximateOrientation::GetHeadingError() const
{
	return quantity<degree::plane_angle>(A00(mVarianceInRadiansSq) * radians);
}

quantity<degree::plane_angle> ApproximateOrientation::GetPitchError() const
{
	return quantity<degree::plane_angle>(A11(mVarianceInRadiansSq) * radians);
}

quantity<degree::plane_angle> ApproximateOrientation::GetRollError() const
{
	return quantity<degree::plane_angle>(A22(mVarianceInRadiansSq) * radians);
}
