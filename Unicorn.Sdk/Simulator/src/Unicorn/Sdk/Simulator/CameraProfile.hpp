#ifndef Unicorn_Sdk_Simulator_CameraProfile_hpp
#define Unicorn_Sdk_Simulator_CameraProfile_hpp

#include <filesystem>
#include <vector>
#include <boost/qvm/vec.hpp>
#include <boost/qvm/vec_access.hpp>

#include <boost/units/quantity.hpp>
#include <boost/units/systems/si/length.hpp>
#include <boost/units/systems/si/plane_angle.hpp>

#include <Unicorn/Utils/Text/utf.hpp>

#include <opencv2/core.hpp>

namespace Unicorn::Sdk::Simulator
{
	enum class CameraOrientation :
		uint8_t
	{
		Identity		= 0,
		_90DegreesCc	= 1,
		_180DegreesCc	= 2,
		_270DegreesCc	= 3,
	};

	//! \cond DEPRECATED
	class [[deprecated]] CameraProfile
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

			using Angle = boost::units::quantity<boost::units::si::plane_angle>;
			using Length = boost::units::quantity<boost::units::si::length>;

			CameraProfile(); // TODO: Document that this is a fallback profile.
			CameraProfile(const std::filesystem::path &calibrationFilePath);
			CameraProfile(const cv::FileStorage &calibrationFile);

			CameraProfile
			(
				cv::Size cameraResolution,
				CvDistortCoefSequence coefSequence,
				CameraOrientation orientation,
				const cv::Matx33d &cameraMatrix,
				const cv::Mat &distCoeffs
			);

			CameraProfile
			(
				boost::qvm::vec<double, 2> focalLengths,
				boost::qvm::vec<double, 2> principalOffset,
				std::vector<double> radialDistortionCoefs,
				boost::qvm::vec<double, 2> tangentalDistortion
			);

			void Save
			(
				cv::FileStorage &calibrationFile,
				cv::Size cameraResolution,
				CvDistortCoefSequence distortCoefSequence
			);

			boost::qvm::vec<Length, 2> GetFocalLengths() const;
			const boost::qvm::vec<Angle, 2> &GetFov() const;

			cv::Mat GenerateCvCameraMatrix
			(
				boost::qvm::vec<uint32_t, 2> sizeInPixels,
				CameraOrientation orientation
			) const;

			cv::Mat GenerateCvDistortionCoefficents
			(
				CvDistortCoefSequence coefs,
				CameraOrientation orientation
			) const;
		private:
			boost::qvm::vec<double, 2> mFocalLengths;				// Focal Length / Sensor Size (along corresponding dimensions)
			boost::qvm::vec<double, 2> mPrincipalOffset;			// Principal Offset / Sensor Size (along corresponding dimensions)
			std::vector<double> mRadialDistortionCoefs;				// _[i] = k_(i+1) // TODO: Opencv has coefs for numerator AND denominator.
			boost::qvm::vec<double, 2> mTangentalDistortionCoefs;	// _[i] = p_(i+1)
			std::vector<boost::qvm::vec<double, 2>> mThinPrismDistortionCoefs;	// X(_[0]) = s_1; Y(_[0]) = s_3
			boost::qvm::vec<double, 2> mTiltDistortionCoefs;		// Y(_) = τ_y (τ = tau)

			// TODO: Does a non-zero principal offset result in an asymmetric FOV?
			boost::qvm::vec<Angle, 2> mFov;	// 2*atan( (Sensor Size/Focal Length) / 2 )

			void Initialize
			(
				cv::Size cameraResolution,
				CvDistortCoefSequence coefSequence,
				CameraOrientation orientation,
				const cv::Matx33d &cameraMatrix,
				const cv::Mat &distCoeffs
			);
	};

	inline boost::qvm::vec<CameraProfile::Length, 2> CameraProfile::GetFocalLengths() const
	{
		return
			{
				Length::from_value(X(mFocalLengths)),
				Length::from_value(Y(mFocalLengths))
			};
	}

	inline const boost::qvm::vec<CameraProfile::Angle, 2> &CameraProfile::GetFov() const
	{
		return mFov;
	}
}

#endif
