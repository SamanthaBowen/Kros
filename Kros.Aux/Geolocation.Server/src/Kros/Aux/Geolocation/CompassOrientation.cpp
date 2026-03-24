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

#include "CompassOrientation.hpp"

#include <Kros/Utils/Math/Constants.hpp>

using namespace std;
using namespace boost::units;
using namespace Kros::Utils::Math;
using namespace Kros::Aux::Geolocation;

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

CompassOrientation::CompassOrientation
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

const euler_angle &CompassOrientation::GetEuler() const
{
	if (!mEuler)
		mEuler = euler_angle(mQuat);

	return *mEuler;
}

quantity<degree::plane_angle> CompassOrientation::GetHeading() const
{
	return quantity<degree::plane_angle>(AdjustHeading(-GetEuler().Yaw));
}

quantity<degree::plane_angle> CompassOrientation::GetPitch() const
{
	return quantity<degree::plane_angle>(GetEuler().Pitch);
}

quantity<degree::plane_angle> CompassOrientation::GetRoll() const
{
	return quantity<degree::plane_angle>(-GetEuler().Roll);
}
