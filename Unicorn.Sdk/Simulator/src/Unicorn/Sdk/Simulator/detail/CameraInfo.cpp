#include <boost/qvm/vec_access.hpp>
#include <Unicorn/Sdk/Simulator/detail/CameraInfo.hpp>

using namespace std;
using namespace std::filesystem;
using namespace boost::qvm;
using namespace boost::units;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Sdk::Simulator::detail;

namespace
{
	void AssertCameraMatElementConstant(double val, double constant)
	{
		if (val != constant)
			throw logic_error("A certain Camera Matrix element not supported.");
	}
}

CameraProfile::CameraProfile()
{
	mPrincipalOffset	= { 0.0, 0.0 };

	mRadialDistortionCoefs.resize(6, 0.0);
	X(mTangentalDistortionCoefs)	= 0.0;
	Y(mTangentalDistortionCoefs)	= 0.0;
	mThinPrismDistortionCoefs.resize(4, 0.0);
	X(mTiltDistortionCoefs)			= 0.0;
	Y(mTiltDistortionCoefs)			= 0.0;

	X(mFocalLengths) = 1.0;
	Y(mFocalLengths) = 1.0;

	X(mFov) = 2*atan(0.5/X(mFocalLengths)) * si::radians;
	Y(mFov) = 2*atan(0.5/Y(mFocalLengths)) * si::radians;
}

CameraProfile::CameraProfile(const path &calibrationFilePath) :
	CameraProfile(cv::FileStorage(calibrationFilePath.string(), cv::FileStorage::READ))
{
}

CameraProfile::CameraProfile(const cv::FileStorage &calibrationFile)
{
	mRadialDistortionCoefs.resize(6, 0.0);
	X(mTangentalDistortionCoefs) = 0.0;
	Y(mTangentalDistortionCoefs) = 0.0;
	mThinPrismDistortionCoefs.resize(4, 0.0);
	X(mTiltDistortionCoefs) = 0.0;
	Y(mTiltDistortionCoefs) = 0.0;

	// TODO: Standard Deviations for Utils::approximate

	cv::Size cameraResolution;
	cv::Mat cameraMatrix;
	cv::Mat distCoeffs;

	if (!calibrationFile["cameraResolution"].isNone())
		calibrationFile["cameraResolution"] >> cameraResolution;
	else if
	(
		!calibrationFile["image_width"].isNone() and
		!calibrationFile["image_height"].isNone()
	)
	{
		calibrationFile["image_width"] >> cameraResolution.width;
		calibrationFile["image_height"] >> cameraResolution.height;
	}
	else
		throw invalid_argument("Missing Camera Resolution");

	if (!calibrationFile["cameraMatrix"].isNone())
		calibrationFile["cameraMatrix"] >> cameraMatrix;
	else if (!calibrationFile["camera_matrix"].isNone())
		calibrationFile["camera_matrix"] >> cameraMatrix;
	else
		throw invalid_argument("Missing Camera Matrix");

	if (!calibrationFile["dist_coeffs"].isNone())
		calibrationFile["dist_coeffs"] >> distCoeffs;
	else if (!calibrationFile["distortion_coefficients"].isNone())
		calibrationFile["distortion_coefficients"] >> distCoeffs;
	else
		throw invalid_argument("Missing Distortion Coefficients");

	cameraMatrix.convertTo(cameraMatrix, CV_64F);
	distCoeffs.convertTo(distCoeffs, CV_64F);

	X(mFocalLengths) = cameraMatrix.at<double>(0, 0) / cameraResolution.width;
	AssertCameraMatElementConstant(cameraMatrix.at<double>(0, 1), 0);
	X(mPrincipalOffset) = cameraMatrix.at<double>(0, 2) / cameraResolution.width;

	AssertCameraMatElementConstant(cameraMatrix.at<double>(1, 0), 0);
	Y(mFocalLengths) = cameraMatrix.at<double>(1, 1) / cameraResolution.height;
	Y(mPrincipalOffset) = cameraMatrix.at<double>(1, 2) / cameraResolution.height;

	AssertCameraMatElementConstant(cameraMatrix.at<double>(2, 0), 0);
	AssertCameraMatElementConstant(cameraMatrix.at<double>(2, 1), 0);
	AssertCameraMatElementConstant(cameraMatrix.at<double>(2, 2), 1);

	auto coefsSequence = CvDistortCoefSequence::K2P2K6S4Tau2;

	if (!calibrationFile["fisheye_model"].isNone())
	{
		bool fisheyeModel;
		calibrationFile["fisheye_model"] >> fisheyeModel;

		if (fisheyeModel)
			coefsSequence = CvDistortCoefSequence::K4;
	}

	switch (coefsSequence)
	{
		case CvDistortCoefSequence::K2P2:
		case CvDistortCoefSequence::K2P2K3:
		case CvDistortCoefSequence::K2P2K6:
		case CvDistortCoefSequence::K2P2K6S4:
		case CvDistortCoefSequence::K2P2K6S4Tau2:
			mRadialDistortionCoefs[0] = distCoeffs.at<double>(0);
			mRadialDistortionCoefs[1] = distCoeffs.at<double>(1);
			X(mTangentalDistortionCoefs) = distCoeffs.at<double>(2);
			Y(mTangentalDistortionCoefs) = distCoeffs.at<double>(3);
			if (distCoeffs.cols >= 5)
				mRadialDistortionCoefs[2] = distCoeffs.at<double>(4);
			if (distCoeffs.cols >= 8)
			{
				mRadialDistortionCoefs[3] = distCoeffs.at<double>(5);
				mRadialDistortionCoefs[4] = distCoeffs.at<double>(6);
				mRadialDistortionCoefs[5] = distCoeffs.at<double>(7);
			}
			if (distCoeffs.cols >= 12)
			{
				mThinPrismDistortionCoefs[0] = distCoeffs.at<double>(8);
				mThinPrismDistortionCoefs[1] = distCoeffs.at<double>(9);
				mThinPrismDistortionCoefs[2] = distCoeffs.at<double>(10);
				mThinPrismDistortionCoefs[3] = distCoeffs.at<double>(11);
			}
			if (distCoeffs.cols >= 14)
			{
				X(mTiltDistortionCoefs) = distCoeffs.at<double>(12);
				Y(mTiltDistortionCoefs) = distCoeffs.at<double>(13);
			}
			break;
		case CvDistortCoefSequence::K4:
			mRadialDistortionCoefs[0] = distCoeffs.at<double>(0);
			mRadialDistortionCoefs[1] = distCoeffs.at<double>(1);
			mRadialDistortionCoefs[2] = distCoeffs.at<double>(2);
			mRadialDistortionCoefs[3] = distCoeffs.at<double>(3);
			break;
	}

	X(mFov) = 2*atan(0.5/X(mFocalLengths)) * si::radians;
	Y(mFov) = 2*atan(0.5/Y(mFocalLengths)) * si::radians;
}

cv::Mat CameraProfile::GenerateCvCameraMatrix
(
	vec<uint32_t, 2> sizeInPixels,
	CameraOrientation orientation
) const
{
	cv::Mat mat(3, 3, CV_64F);

	double focalLengthX = X(mFocalLengths) * X(sizeInPixels);
	double focalLengthY = Y(mFocalLengths) * Y(sizeInPixels);
	double principalOffsetX = X(mPrincipalOffset) * X(sizeInPixels);
	double principalOffsetY = Y(mPrincipalOffset) * Y(sizeInPixels);

	switch (orientation)
	{
		case CameraOrientation::Identity:
		case CameraOrientation::_180DegreesCc:
			break;
		case CameraOrientation::_90DegreesCc:
		case CameraOrientation::_270DegreesCc:
			swap(focalLengthX, focalLengthY);
			swap(principalOffsetX, principalOffsetY);
			throw logic_error("Sideways not yet supported.");
			break;
	}

	switch (orientation)
	{
		case CameraOrientation::Identity:
			break;
		case CameraOrientation::_180DegreesCc:
			principalOffsetX = X(sizeInPixels) - principalOffsetX;
			principalOffsetY = Y(sizeInPixels) - principalOffsetY;
			break;
		case CameraOrientation::_90DegreesCc:
		case CameraOrientation::_270DegreesCc:
			throw logic_error("Sideways not yet supported.");

	}

	mat.at<double>(0, 0) = focalLengthX;
	mat.at<double>(0, 1) = 0;
	mat.at<double>(0, 2) = principalOffsetX;
	mat.at<double>(1, 0) = 0;
	mat.at<double>(1, 1) = focalLengthY;
	mat.at<double>(1, 2) = principalOffsetY;
	mat.at<double>(2, 0) = 0;
	mat.at<double>(2, 1) = 0;
	mat.at<double>(2, 2) = 1;

	return mat;
}

cv::Mat CameraProfile::GenerateCvDistortionCoefficents
(
	CvDistortCoefSequence coefs,
	CameraOrientation orientation
) const
{
	// TODO: Use orientation here to?

	const double radial0 = mRadialDistortionCoefs.at(0);
	const double radial1 = mRadialDistortionCoefs.at(1);

	switch (coefs)
	{
		case CvDistortCoefSequence::K2P2:
			return
				cv::Mat
				(
					{
						radial0,
						radial1,
						X(mTangentalDistortionCoefs),
						Y(mTangentalDistortionCoefs)
					}
				);
		case CvDistortCoefSequence::K4:
			return
				cv::Mat
				(
					{
						radial0,
						radial1,
						mRadialDistortionCoefs.at(2),
						mRadialDistortionCoefs.at(3)
					}
				);
		case CvDistortCoefSequence::K2P2K3:
			return
				cv::Mat
				(
					{
						radial0,
						radial1,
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
						radial0,
						radial1,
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

CameraInfo::CameraInfo
(
	const utf8 &devicePath,
	CameraOrientation orientation,
	CameraProfile &&profile
) :
	mDevicePath(devicePath),
	mOrientation(orientation),
	mProfile(move(profile))
{
}

CameraInfo::CameraInfo
(
	const utf8 &devicePath,
	CameraOrientation orientation,
	const path &profilePath
) :
	mDevicePath(devicePath),
	mOrientation(orientation),
	mProfile(profilePath)
{
}
