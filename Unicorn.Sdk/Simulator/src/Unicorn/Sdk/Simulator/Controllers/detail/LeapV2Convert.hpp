#ifndef Unicorn_Sdk_Simulator_Controllers_detail_LeapV2Convert_hpp
#define Unicorn_Sdk_Simulator_Controllers_detail_LeapV2Convert_hpp

#include <boost/units/systems/si/prefixes.hpp>
#include <boost/units/systems/si/length.hpp>
#include <boost/units/systems/si/time.hpp>
#include <boost/units/systems/si/velocity.hpp>
#include <Leap.h>
#include <Unicorn/Xr/Handedness.hpp>
#include <Unicorn/Xr/detail/BoostQvmToOgre.hpp>

namespace Unicorn::Sdk::Simulator::Controllers::detail
{
	inline Ogre::Matrix4 ToOgre(const Leap::Matrix &leap)
	{
		Ogre::Real a[4][4];
		leap.toArray4x4((Ogre::Real *)(a));

		return Ogre::Matrix4((const Ogre::Real *)(a));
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

	inline boost::qvm::quat<double> FromBasisToBoostQvm(Leap::Matrix leap, Xr::Handedness handedness)
	{
		if (handedness == Xr::Handedness::LeftHanded)
			leap.xBasis *= -1.0;

		const Ogre::Matrix4 basisO = ToOgre(leap);

		return inverse(Xr::detail::ToBoostQvmNormalized(basisO.extractQuaternion()));
	}
}

#endif
