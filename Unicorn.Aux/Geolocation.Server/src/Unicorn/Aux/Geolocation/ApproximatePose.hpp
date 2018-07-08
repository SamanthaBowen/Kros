#ifndef Unicorn_Aux_Geolocation_ApproximatePose_hpp
#define Unicorn_Aux_Geolocation_ApproximatePose_hpp

#include <Unicorn/Utils/Math/BoostExtension/approximate.hpp>
#include "Pose.hpp"

namespace Unicorn
{
namespace Aux
{
namespace Geolocation
{
	/*!
		\brief Represents an approximate position and orientation.
	*/
	/* TODO:
	This will require support for approximate quaternions.

	struct ApproximatePose
	{
		public:
			using Length = boost::units::quantity<boost::units::si::length>;

			ApproximatePose(const Pose &exactPose);

			Unicorn::Utils::Math::approximate<boost::qvm::vec<Length, 3>> Position;
			Unicorn::Utils::Math::approximate<boost::qvm::quat<double>> Orientation;

			explicit operator Pose() const;

			// TODO: Pose operator*(const Pose &rhs) const;
	};

	inline ApproximatePose::ApproximatePose(const Pose &exactPose) :
		Position(exactPose.Position),
		Orientation(exactPose.Orientation)
	{
	}
	*/
}
}
}

#endif
