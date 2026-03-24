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
