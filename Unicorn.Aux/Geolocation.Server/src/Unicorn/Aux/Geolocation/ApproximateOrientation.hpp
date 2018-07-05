#ifndef Unicorn_Aux_Geolocation_ApproximateOrientation_hpp
#define Unicorn_Aux_Geolocation_ApproximateOrientation_hpp

#include "Orientation.hpp"

#include <boost/qvm/mat.hpp>
#include <boost/qvm/mat_operations.hpp>

namespace Unicorn
{
namespace Aux
{
namespace Geolocation
{
	class ApproximateOrientation
	{
		public:
			using Angle = boost::units::quantity<boost::units::degree::plane_angle>;

			explicit ApproximateOrientation(const Orientation &exactValue);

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
			mutable std::optional<detail::EulerAngle> mMeanEuler;

			const detail::EulerAngle &GetMeanEuler() const;
	};

	inline ApproximateOrientation::ApproximateOrientation(const Orientation &exactValue) :
		mMean(exactValue.GetQuaternion()),
		mVarianceInRadiansSq(boost::qvm::zero_mat<double, 3, 3>())
	{
	}

	inline double ApproximateOrientation::GetHeadingInDegrees() const
	{
		return GetHeading() / boost::units::degree::degrees;
	}

	inline double ApproximateOrientation::GetPitchInDegrees() const
	{
		return GetPitch() / boost::units::degree::degrees;
	}

	inline double ApproximateOrientation::GetRollInDegrees() const
	{
		return GetRoll() / boost::units::degree::degrees;
	}
}
}
}

#endif
