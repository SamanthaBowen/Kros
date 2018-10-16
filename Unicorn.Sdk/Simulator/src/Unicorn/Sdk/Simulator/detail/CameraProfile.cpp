#include "CameraProfile.hpp"

#include <boost/qvm/vec_access.hpp>

using namespace std;
using namespace boost::qvm;
using namespace Unicorn::Sdk::Simulator::detail;

cv::Mat CameraProfile::GenerateCvCameraMatrix(vec<uint32_t, 2> sizeInPixels) const
{
	cv::Mat mat(3, 3, CV_64F);

	*mat.ptr<double>(0, 0) = X(mFocalLengths) * X(sizeInPixels);
	*mat.ptr<double>(0, 1) = 0;
	*mat.ptr<double>(0, 2) = X(mPrincipalOffset) * X(sizeInPixels);
	*mat.ptr<double>(1, 0) = 0;
	*mat.ptr<double>(1, 1) = Y(mFocalLengths) * Y(sizeInPixels);
	*mat.ptr<double>(1, 2) = Y(mPrincipalOffset) * Y(sizeInPixels);
	*mat.ptr<double>(2, 0) = 0;
	*mat.ptr<double>(2, 1) = 0;
	*mat.ptr<double>(2, 2) = 1;

	return mat;
}

cv::Mat CameraProfile::GenerateCvDistortionCoefficents(CvDistortCoefSequence coefs) const
{
	switch (coefs)
	{
		case CvDistortCoefSequence::K2P2:
			return
				cv::Mat
				(
					{
						mRadialDistortionCoefs.at(0),
						mRadialDistortionCoefs.at(1),
						X(mTangentalDistortionCoefs),
						Y(mTangentalDistortionCoefs)
					}
				);
		case CvDistortCoefSequence::K4:
			return
				cv::Mat
				(
					{
						mRadialDistortionCoefs.at(0),
						mRadialDistortionCoefs.at(1),
						mRadialDistortionCoefs.at(2),
						mRadialDistortionCoefs.at(3)
					}
				);
		case CvDistortCoefSequence::K2P2K3:
			return
				cv::Mat
				(
					{
						mRadialDistortionCoefs.at(0),
						mRadialDistortionCoefs.at(1),
						X(mTangentalDistortionCoefs),
						Y(mTangentalDistortionCoefs),
						mRadialDistortionCoefs.at(2)
					}
				);
		case CvDistortCoefSequence::K2P2K6:
			return
				cv::Mat
				(
					{
						mRadialDistortionCoefs.at(0),
						mRadialDistortionCoefs.at(1),
						X(mTangentalDistortionCoefs),
						Y(mTangentalDistortionCoefs),
						mRadialDistortionCoefs.at(2),
						mRadialDistortionCoefs.at(3),
						mRadialDistortionCoefs.at(4),
						mRadialDistortionCoefs.at(5)
					}
				);
		case CvDistortCoefSequence::K2P2K6S4:
			return
				cv::Mat
				(
					{
						mRadialDistortionCoefs.at(0),
						mRadialDistortionCoefs.at(1),
						X(mTangentalDistortionCoefs),
						Y(mTangentalDistortionCoefs),
						mRadialDistortionCoefs.at(2),
						mRadialDistortionCoefs.at(3),
						mRadialDistortionCoefs.at(4),
						mRadialDistortionCoefs.at(5),
						mThinPrismDistortionCoefs.at(0),
						mThinPrismDistortionCoefs.at(1),
						mThinPrismDistortionCoefs.at(2),
						mThinPrismDistortionCoefs.at(3)
					}
				);
		case CvDistortCoefSequence::K2P2K6S4Tau2:
			return
				cv::Mat
				(
					{
						mRadialDistortionCoefs.at(0),
						mRadialDistortionCoefs.at(1),
						X(mTangentalDistortionCoefs),
						Y(mTangentalDistortionCoefs),
						mRadialDistortionCoefs.at(2),
						mRadialDistortionCoefs.at(3),
						mRadialDistortionCoefs.at(4),
						mRadialDistortionCoefs.at(5),
						mThinPrismDistortionCoefs.at(0),
						mThinPrismDistortionCoefs.at(1),
						mThinPrismDistortionCoefs.at(2),
						mThinPrismDistortionCoefs.at(3),
						X(mTiltDistortionCoefs),
						Y(mTiltDistortionCoefs)
					}
				);
	}

	throw invalid_argument("Invalid Enum Value");
}
