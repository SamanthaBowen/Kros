/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#include "ApproximateCompassOrientation.hpp"

#include <boost/qvm/mat_access.hpp>

using namespace std;

using namespace boost::qvm;
using namespace boost::units;
using namespace boost::units::si;

using namespace Kros::Utils::Math;
using namespace Kros::Aux::Geolocation;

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
