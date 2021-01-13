#ifndef Kros_Aux_Geolocation_ApproximatePose_hpp
#define Kros_Aux_Geolocation_ApproximatePose_hpp

#include <Kros/Utils/Math/BoostExtension/approximate.hpp>
#include "Pose.hpp"

namespace Kros::Aux::Geolocation
{
	//! \brief Represents an approximate position and orientation.
	/* TODO:
	This will require support for approximate quaternions.

	struct ApproximatePose
	{
		public:
			using Length = boost::units::quantity<boost::units::si::length>;

			ApproximatePose(const Pose &exactPose);

			Kros::Utils::Math::approximate<boost::qvm::vec<Length, 3>> Position;
			Kros::Utils::Math::approximate<boost::qvm::quat<double>> Orientation;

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

#endif
