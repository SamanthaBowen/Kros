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

#ifndef Kros_Aux_Geolocation_ApproximateCompassOrientation_hpp
#define Kros_Aux_Geolocation_ApproximateCompassOrientation_hpp

#include "CompassOrientation.hpp"

#include <boost/qvm/mat.hpp>
#include <boost/qvm/mat_operations.hpp>

namespace Kros::Aux::Geolocation
{
	class ApproximateCompassOrientation
	{
		public:
			using Angle = boost::units::quantity<boost::units::degree::plane_angle>;

			explicit ApproximateCompassOrientation(const CompassOrientation &exactValue);

			/*!
				\brief Gets the heading in the range [0°, 360°) where 0° is due north and 90° is due east.

				The range and direction differs from euler_angle.GetHeading.
			*/
			Angle GetHeading() const;

			//! \brief Gets the pitch.
			Angle GetPitch() const;

			//! \brief Gets the roll.
			Angle GetRoll() const;

			Angle GetHeadingError() const;
			Angle GetPitchError() const;
			Angle GetRollError() const;
		private:
			boost::qvm::quat<double> mMean;

			// TODO: Document that this is yaw/heading, pitch, and roll (in that order).
			boost::qvm::mat<double, 3, 3> mVarianceInRadiansSq;
			mutable std::optional<Utils::Math::euler_angle> mMeanEuler;

			const Utils::Math::euler_angle &GetMeanEuler() const;
	};

	inline ApproximateCompassOrientation::ApproximateCompassOrientation(const CompassOrientation &exactValue) :
		mMean(exactValue.GetQuaternion()),
		mVarianceInRadiansSq(boost::qvm::zero_mat<double, 3, 3>())
	{
	}
}

#endif
