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

#ifndef Kros_Sdk_Simulator_Controllers_detail_LeapV2Convert_hpp
#define Kros_Sdk_Simulator_Controllers_detail_LeapV2Convert_hpp

// TODO: Don't have two copies of this file in the Kros project.
// TODO: WARNING: THIS DOES NOT USE UNITS.

#include <boost/qvm/mat.hpp>
#include <boost/qvm/mat_access.hpp>
#include <boost/qvm/quat_access.hpp>
#include <boost/qvm/quat_operations.hpp>
#include <boost/units/systems/si/prefixes.hpp>

#ifdef WITH_LEAPORION
#include <LeapC++.h>
#else
#include <Leap.h>
#endif

#include "Kros/InternalTools/RemoteSkeleton/Pose.hpp"

#ifndef NO_KROS
#include <boost/units/systems/si/length.hpp>
#include <boost/units/systems/si/time.hpp>
#include <boost/units/systems/si/velocity.hpp>
#endif

enum class Handedness
{
	LeftHanded,
	RightHanded
};

using Length = Kros::InternalTools::RemoteSkeleton::Pose::Length;

inline boost::qvm::mat<double, 4, 4> ToBoostQvm(const Leap::Matrix &leap)
{
	double a[4][4];
	leap.toArray4x4((double *)(a));

	return
		boost::qvm::mat<double, 4, 4>
		{
			a[0][0], a[0][1], a[0][2], a[0][3],
			a[1][0], a[1][1], a[1][2], a[1][3],
			a[2][0], a[2][1], a[2][2], a[2][3],
			a[3][0], a[3][1], a[3][2], a[3][3]
		};
}

inline Length FromLeapToXrLength(float leap)
{
	#ifndef NO_KROS
	return
		Length
		(
			leap * boost::units::si::milli * boost::units::si::meters
		);
	#else
		return leap * 1/1000.0;
	#endif
}

#ifndef NO_KROS
inline boost::units::quantity<boost::units::si::velocity> FromLeapToXrVelocity(float leap)
{
	return
		boost::units::quantity<boost::units::si::velocity>
		(
			leap * boost::units::si::milli * boost::units::si::meters / boost::units::si::second
		);
}
#endif

inline
boost::qvm::vec<Length, 3>
ToXrPosition(const Leap::Vector &leap)
{
	return
		{
			FromLeapToXrLength(leap.x),
			FromLeapToXrLength(leap.y),
			FromLeapToXrLength(leap.z)
		};
}

#ifndef NO_KROS
inline
boost::qvm::vec<boost::units::quantity<boost::units::si::velocity>, 3>
ToXrVelocity(const Leap::Vector &leap)
{
	return
		{
			FromLeapToXrVelocity(leap.x),
			FromLeapToXrVelocity(leap.y),
			FromLeapToXrVelocity(leap.z)
		};
}
#endif

/*
	Rotation Matrix to Quaternion

	https://en.wikipedia.org/wiki/Rotation_formalisms_in_three_dimensions#Rotation_matrix_%E2%86%94_quaternion
	http://www.euclideanspace.com/maths/geometry/rotations/conversions/matrixToQuaternion/
*/
inline boost::qvm::quat<double> FromRotationMatrixToNormalizedQuaternion(const boost::qvm::mat<double, 4, 4> &matrix)
{
	boost::qvm::quat<double> q;

	S(q) = sqrt(1.0 + A00(matrix) + A11(matrix) + A22(matrix))/2.0;
	X(q) = (A21(matrix) - A12(matrix))/(4 * S(q));
	Y(q) = (A02(matrix) - A20(matrix))/(4 * S(q));
	Z(q) = (A10(matrix) - A01(matrix))/(4 * S(q));

	if (mag_sqr(q) != 0)
		return normalized(q);
	else
	{
		std::cerr << "Bad Rotation Matrix!" << std::endl;
		return boost::qvm::identity_quat<double>();
	}
}

inline boost::qvm::quat<double> DeNan(boost::qvm::quat<double> q)
{
	if
	(
		!isnan(S(q)) and
		!isnan(X(q)) and
		!isnan(Y(q)) and
		!isnan(Z(q))
	)
		return q;
	else
	{
		std::cerr << "NaN Quaternion!" << std::endl;
		return boost::qvm::identity_quat<double>();
	}
}

inline boost::qvm::quat<double> FromBasisToBoostQvm(Leap::Matrix leap, Handedness handedness)
{
	if (handedness == Handedness::LeftHanded)
		leap.xBasis *= -1.0;

	const auto basis = ToBoostQvm(leap);
	return DeNan(inverse(FromRotationMatrixToNormalizedQuaternion(basis)));
}

#endif
