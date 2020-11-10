#ifndef Unicorn_Aux_Geolocation_CompassOrientation_hpp
#define Unicorn_Aux_Geolocation_CompassOrientation_hpp

#include <optional>

#include <boost/qvm/quat.hpp>
#include <boost/qvm/quat_operations.hpp>
#include <boost/units/systems/angle/degrees.hpp>

#include <Unicorn/Utils/Math/euler_angle.hpp>

namespace Unicorn::Aux::Geolocation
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

			/*!
				\brief Construct with due north heading, 0° pitch, and 0° roll.
			*/
			CompassOrientation();

			/*!
				\brief Construct with a rotation quaternion relative to due north heading.
			*/
			explicit CompassOrientation(const boost::qvm::quat<double> &quaternion);

			/*!
				\brief Construct with the given heading, 0° pitch, and 0° roll.
			*/
			explicit CompassOrientation(Angle heading);

			CompassOrientation(Angle heading, Angle pitch, Angle roll);

			/*!
				\brief Implicit cast to rotation quaternion relative to due north.

				Same as GetQuaternion.
			*/
			operator const boost::qvm::quat<double> &() const;

			/*!
				\brief Gets the rotation quaternion relative to due north.
			*/
			const boost::qvm::quat<double> &GetQuaternion() const;

			/*!
				\brief Gets the heading in the range of [0°, 360°) where 0° is due north and 90° is due east.

				The range and direction differs from euler_angle.GetHeading.
			*/
			Angle GetHeading() const;

			/*!
				\brief Gets the pitch.
			*/
			Angle GetPitch() const;

			/*!
				\brief Gets the roll.
			*/
			Angle GetRoll() const;

			/*!
				\brief Gets the heading in the range of [0°, 360°) where 0° is due north and 90° is due east, divided by 1°.

				The range and direction differs from euler_angle.GetHeading.
			*/
			double GetHeadingInDegrees() const;

			double GetPitchInDegrees() const;
			double GetRollInDegrees() const;

			/*!
				\brief Gets the heading in the range of [0°, 360°) where 0° is due north and 90° is due east, divided by 1 radian.

				The range and direction differs from euler_angle.GetHeading.
			*/
			double GetHeadingInRadians() const;

			double GetPitchInRadians() const;
			double GetRollInRadians() const;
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

	inline double CompassOrientation::GetHeadingInDegrees() const
	{
		return GetHeading() / boost::units::degree::degrees;
	}

	inline double CompassOrientation::GetPitchInDegrees() const
	{
		return GetPitch() / boost::units::degree::degrees;
	}

	inline double CompassOrientation::GetRollInDegrees() const
	{
		return GetRoll() / boost::units::degree::degrees;
	}

	inline double CompassOrientation::GetHeadingInRadians() const
	{
		return boost::units::quantity<boost::units::si::plane_angle>(GetHeading()) / boost::units::si::radians;
	}

	inline double CompassOrientation::GetPitchInRadians() const
	{
		return boost::units::quantity<boost::units::si::plane_angle>(GetPitch()) / boost::units::si::radians;
	}

	inline double CompassOrientation::GetRollInRadians() const
	{
		return boost::units::quantity<boost::units::si::plane_angle>(GetRoll()) / boost::units::si::radians;
	}
}

#endif
