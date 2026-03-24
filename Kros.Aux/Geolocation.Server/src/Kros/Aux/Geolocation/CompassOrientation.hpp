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

#ifndef Kros_Aux_Geolocation_CompassOrientation_hpp
#define Kros_Aux_Geolocation_CompassOrientation_hpp

#include <optional>

#include <boost/qvm/quat.hpp>
#include <boost/qvm/quat_operations.hpp>
#include <boost/units/systems/angle/degrees.hpp>

#include <Kros/Utils/Math/euler_angle.hpp>

namespace Kros::Aux::Geolocation
{
	/*!
		\brief Represents a orientation relative to a location on Earth.

		This includes the heading that a traditional compass provides, but also the pitch and roll.

		Note that some of the angle values do not have the same ranges as euler_angle.
	*/
	class CompassOrientation
	{
		public:
			using Angle = boost::units::quantity<boost::units::degree::plane_angle>;

			//! \brief Construct with due north heading, 0° pitch, and 0° roll.
			CompassOrientation();

			//! \brief Construct with a rotation quaternion relative to due north heading.
			explicit CompassOrientation(const boost::qvm::quat<double> &quaternion);

			//! \brief Construct with the given heading, 0° pitch, and 0° roll.
			explicit CompassOrientation(Angle heading);

			CompassOrientation(Angle heading, Angle pitch, Angle roll);

			/*!
				\brief Implicit cast to rotation quaternion relative to due north.

				Same as GetQuaternion.
			*/
			operator const boost::qvm::quat<double> &() const;

			//! \brief Gets the rotation quaternion relative to due north.
			const boost::qvm::quat<double> &GetQuaternion() const;

			/*!
				\brief Gets the heading in the range [0°, 360°) where 0° is due north and 90° is due east.

				The range and direction differs from euler_angle.GetHeading.
			*/
			Angle GetHeading() const;

			//! \brief Gets the pitch.
			Angle GetPitch() const;

			//! \brief Gets the roll.
			Angle GetRoll() const;
		private:
			boost::qvm::quat<double> mQuat;
			mutable std::optional<Utils::Math::euler_angle> mEuler;

			const Utils::Math::euler_angle &GetEuler() const;
	};

	inline CompassOrientation::CompassOrientation() :
		mQuat(boost::qvm::identity_quat<double>())
	{
	}

	inline CompassOrientation::CompassOrientation(const boost::qvm::quat<double> &quaternion) :
		mQuat(quaternion)
	{
	}

	inline CompassOrientation::CompassOrientation(Angle heading) :
		CompassOrientation
		(
			heading,
			0 * boost::units::degree::degrees,
			0 * boost::units::degree::degrees
		)
	{
	}

	inline CompassOrientation::operator const boost::qvm::quat<double> &() const
	{
		return GetQuaternion();
	}

	inline const boost::qvm::quat<double> &CompassOrientation::GetQuaternion() const
	{
		return mQuat;
	}
}

#endif
