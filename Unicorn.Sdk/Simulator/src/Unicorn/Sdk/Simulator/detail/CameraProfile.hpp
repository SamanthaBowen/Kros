#ifndef Unicorn_Sdk_Simulator_detail_CameraProfile_hpp
#define Unicorn_Sdk_Simulator_detail_CameraProfile_hpp

#include <vector>
#include <boost/qvm/vec.hpp>

#include <boost/units/quantity.hpp>
#include <boost/units/systems/si/length.hpp>

#include <opencv2/core.hpp>

namespace Unicorn::Sdk::Simulator::detail
{
	class CameraProfile
	{
		public:
			enum class CvDistortCoefSequence
			{
				K2P2			= 0x1		| 0x2,
				K4				= 0x1		| 0x4,
				K2P2K3			= K2P2		| 0x8,
				K2P2K6			= K2P2K3	| 0x10,
				K2P2K6S4		= K2P2K6	| 0x20,
				K2P2K6S4Tau2	= K2P2K6S4	| 0x40,
			};

			using Length = boost::units::quantity<boost::units::si::length>;

			cv::Mat GenerateCvCameraMatrix(boost::qvm::vec<uint32_t, 2> sizeInPixels) const;
			cv::Mat GenerateCvDistortionCoefficents(CvDistortCoefSequence coefs) const;
		private:
			boost::qvm::vec<double, 2> mFocalLengths;				// Focal Length / Sensor Size (along corresponding dimensions)
			boost::qvm::vec<double, 2> mPrincipalOffset;			// Principal Offset / Sensor Size (along corresponding dimensions)
			std::vector<double> mRadialDistortionCoefs;				// _[i] = k_(i+1)
			boost::qvm::vec<double, 2> mTangentalDistortionCoefs;	// _[i] = p_(i+1)
			std::vector<double> mThinPrismDistortionCoefs;			// _[i] = s_(i+1)
			boost::qvm::vec<double, 2> mTiltDistortionCoefs;		// Y(_) = τ_y (τ = tau)
	};
}

#endif
