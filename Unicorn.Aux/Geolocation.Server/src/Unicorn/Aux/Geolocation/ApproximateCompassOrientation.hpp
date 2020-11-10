#ifndef Unicorn_Aux_Geolocation_ApproximateCompassOrientation_hpp
#define Unicorn_Aux_Geolocation_ApproximateCompassOrientation_hpp

#include "CompassOrientation.hpp"

#include <boost/qvm/mat.hpp>
#include <boost/qvm/mat_operations.hpp>

namespace Unicorn::Aux::Geolocation
{
	class ApproximateCompassOrientation
	{
		public:
			using Angle = boost::units::quantity<boost::units::degree::plane_angle>;

			explicit ApproximateCompassOrientation(const CompassOrientation &exactValue);

			Angle GetHeading() const;
			Angle GetPitch() const;
			Angle GetRoll() const;

			double GetHeadingInDegrees() const;
			double GetPitchInDegrees() const;
			double GetRollInDegrees() const;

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

	inline double ApproximateCompassOrientation::GetHeadingInDegrees() const
	{
		return GetHeading() / boost::units::degree::degrees;
	}

	inline double ApproximateCompassOrientation::GetPitchInDegrees() const
	{
		return GetPitch() / boost::units::degree::degrees;
	}

	inline double ApproximateCompassOrientation::GetRollInDegrees() const
	{
		return GetRoll() / boost::units::degree::degrees;
	}
}

#endif
