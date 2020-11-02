#ifndef Unicorn_Aux_Geolocation_Orientation_hpp
#define Unicorn_Aux_Geolocation_Orientation_hpp

#include <optional>

#include <boost/qvm/quat.hpp>
#include <boost/qvm/quat_operations.hpp>
#include <boost/units/systems/angle/degrees.hpp>

#include <Unicorn/Utils/Math/euler_angle.hpp>

namespace Unicorn::Aux::Geolocation
{
	// TODO: Rename to CompassOrientation?
	class Orientation
	{
		public:
			using Angle = boost::units::quantity<boost::units::degree::plane_angle>;

			Orientation();
			explicit Orientation(const boost::qvm::quat<double> &quaternion);
			explicit Orientation(Angle heading);
			Orientation(Angle heading, Angle pitch, Angle roll);

			operator const boost::qvm::quat<double> &() const;

			const boost::qvm::quat<double> &GetQuaternion() const;

			// TODO: Document forward=0°, right=90°, range=[0°, 360°); forward or north?

			Angle GetHeading() const;

			Angle GetPitch() const;
			Angle GetRoll() const;

			double GetHeadingInDegrees() const;
			double GetPitchInDegrees() const;
			double GetRollInDegrees() const;

			double GetHeadingInRadians() const;
			double GetPitchInRadians() const;
			double GetRollInRadians() const;
		private:
			boost::qvm::quat<double> mQuat;
			mutable std::optional<Utils::Math::euler_angle> mEuler;

			const Utils::Math::euler_angle &GetEuler() const;
	};

	inline Orientation::Orientation() :
		mQuat(boost::qvm::identity_quat<double>())
	{
	}

	inline Orientation::Orientation(const boost::qvm::quat<double> &quaternion) :
		mQuat(quaternion)
	{
	}

	inline Orientation::Orientation(Angle heading) :
		Orientation
		(
			heading,
			0 * boost::units::degree::degrees,
			0 * boost::units::degree::degrees
		)
	{
	}

	inline Orientation::operator const boost::qvm::quat<double> &() const
	{
		return GetQuaternion();
	}

	inline const boost::qvm::quat<double> &Orientation::GetQuaternion() const
	{
		return mQuat;
	}

	inline double Orientation::GetHeadingInDegrees() const
	{
		return GetHeading() / boost::units::degree::degrees;
	}

	inline double Orientation::GetPitchInDegrees() const
	{
		return GetPitch() / boost::units::degree::degrees;
	}

	inline double Orientation::GetRollInDegrees() const
	{
		return GetRoll() / boost::units::degree::degrees;
	}

	inline double Orientation::GetHeadingInRadians() const
	{
		return boost::units::quantity<boost::units::si::plane_angle>(GetHeading()) / boost::units::si::radians;
	}

	inline double Orientation::GetPitchInRadians() const
	{
		return boost::units::quantity<boost::units::si::plane_angle>(GetPitch()) / boost::units::si::radians;
	}

	inline double Orientation::GetRollInRadians() const
	{
		return boost::units::quantity<boost::units::si::plane_angle>(GetRoll()) / boost::units::si::radians;
	}
}

#endif
