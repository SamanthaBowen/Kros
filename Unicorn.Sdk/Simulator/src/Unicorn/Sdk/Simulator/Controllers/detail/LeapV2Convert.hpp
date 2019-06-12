#ifndef Unicorn_Sdk_Simulator_Controllers_detail_LeapV2Convert_hpp
#define Unicorn_Sdk_Simulator_Controllers_detail_LeapV2Convert_hpp

#include <boost/units/systems/si/prefixes.hpp>
#include <boost/units/systems/si/length.hpp>
#include <Leap.h>
#include <Unicorn/Xr/detail/BoostQvmToOgre.hpp>

namespace Unicorn::Sdk::Simulator::Controllers::detail
{
	inline Ogre::Matrix4 ToOgre(const Leap::Matrix &leap)
	{
		Ogre::Real a[4][4];
		leap.toArray4x4((Ogre::Real *)(a));

		return Ogre::Matrix4((const Ogre::Real *)(a));
	}

	inline
	boost::qvm::vec<boost::units::quantity<boost::units::si::length>, 3>
	ToXrPosition(const Leap::Vector &leap)
	{
		return
			{
				boost::units::quantity<boost::units::si::length>(leap.x * boost::units::si::milli * boost::units::si::meters),
				boost::units::quantity<boost::units::si::length>(leap.y * boost::units::si::milli * boost::units::si::meters),
				boost::units::quantity<boost::units::si::length>(leap.z * boost::units::si::milli * boost::units::si::meters)
			};
	}
}

#endif
