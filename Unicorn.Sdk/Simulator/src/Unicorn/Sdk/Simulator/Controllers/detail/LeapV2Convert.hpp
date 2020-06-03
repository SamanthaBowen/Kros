#ifndef Unicorn_Sdk_Simulator_Controllers_detail_LeapV2Convert_hpp
#define Unicorn_Sdk_Simulator_Controllers_detail_LeapV2Convert_hpp

#include <boost/qvm/mat.hpp>
#include <boost/units/systems/si/prefixes.hpp>
#include <boost/units/systems/si/length.hpp>
#include <boost/units/systems/si/time.hpp>
#include <boost/units/systems/si/velocity.hpp>
#include <Leap.h>
#include <Unicorn/Xr/Handedness.hpp>
#include <Unicorn/Xr/detail/BoostQvmToOgre.hpp>

namespace Unicorn::Sdk::Simulator::Controllers::detail
{
	/*
	inline Ogre::Matrix4 ToOgre(const Leap::Matrix &leap)
	{
		Ogre::Real a[4][4];
		leap.toArray4x4((Ogre::Real *)(a));

		return Ogre::Matrix4((const Ogre::Real *)(a));
	}
	*/

	inline boost::qvm::mat<double, 4, 4> ToBoostQvm(const Leap::Matrix &leap)
	{
		double a[4][4];
		leap.toArray4x4((double *)(a));

		// TODO: Use mref?
		return
			boost::qvm::mat<double, 4, 4>
			{
				a[0][0], a[0][1], a[0][2], a[0][3],
				a[1][0], a[1][1], a[1][2], a[1][3],
				a[2][0], a[2][1], a[2][2], a[2][3],
				a[3][0], a[3][1], a[3][2], a[3][3]
			};
	}

	inline boost::units::quantity<boost::units::si::length> FromLeapToXrLength(float leap)
	{
		return
			boost::units::quantity<boost::units::si::length>
			(
				leap * boost::units::si::milli * boost::units::si::meters
			);
	}

	inline boost::units::quantity<boost::units::si::velocity> FromLeapToXrVelocity(float leap)
	{
		return
			boost::units::quantity<boost::units::si::velocity>
			(
				leap * boost::units::si::milli * boost::units::si::meters / boost::units::si::second
			);
	}

	inline
	boost::qvm::vec<boost::units::quantity<boost::units::si::length>, 3>
	ToXrPosition(const Leap::Vector &leap)
	{
		return
			{
				FromLeapToXrLength(leap.x),
				FromLeapToXrLength(leap.y),
				FromLeapToXrLength(leap.z)
			};
	}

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

		return normalized(q);
	}

	inline boost::qvm::quat<double> FromBasisToBoostQvm(Leap::Matrix leap, Xr::Handedness handedness)
	{
		if (handedness == Xr::Handedness::LeftHanded)
			leap.xBasis *= -1.0;

		const auto basis = ToBoostQvm(leap);
		return inverse(FromRotationMatrixToNormalizedQuaternion(basis));
	}
}

#endif
