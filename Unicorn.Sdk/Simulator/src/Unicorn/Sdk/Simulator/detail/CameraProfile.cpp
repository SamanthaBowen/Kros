#include "CameraProfile.hpp"

#include <boost/qvm/vec_access.hpp>

using namespace std;
using namespace boost::qvm;
using namespace boost::units;

using namespace Unicorn::Sdk::Simulator::detail;

namespace
{
	void AssertCameraMatElementConstant(double val, double constant)
	{
		if (val != constant)
			throw logic_error("A certain Camera Matrix element not supported.");
	}
}

CameraProfile::CameraProfile(const cv::FileStorage &calibrationFile)
{
	// TODO: Standard Deviations for Utils::approximate

	cv::Size cameraResolution;
	cv::Mat cameraMatrix;
	cv::Mat distCoeffs;

	if (!calibrationFile["cameraResolution"].isNone())
		calibrationFile["cameraResolution"] >> cameraResolution;
	else if
	(
		!calibrationFile["image_Width"].isNone() and
		!calibrationFile["image_Height"].isNone()
	)
	{
		calibrationFile["image_Width"] >> cameraResolution.width;
		calibrationFile["image_Height"] >> cameraResolution.height;
	}
	else
		throw invalid_argument("Missing Camera Resolution");

	if (!calibrationFile["cameraMatrix"].isNone())
		calibrationFile["cameraMatrix"] >> cameraMatrix;
	else if (!calibrationFile["Camera_Matrix"].isNone())
		calibrationFile["Camera_Matrix"] >> cameraMatrix;
	else
		throw invalid_argument("Missing Camera Matrix");

	if (!calibrationFile["dist_coeffs"].isNone())
		calibrationFile["dist_coeffs"] >> distCoeffs;
	else if (!calibrationFile["Distortion_Coefficients"].isNone())
		calibrationFile["Distortion_Coefficients"] >> distCoeffs;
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
			mRadialDistortionCoefs.push_back(distCoeffs.at<double>(0));
			mRadialDistortionCoefs.push_back(distCoeffs.at<double>(1));
			X(mTangentalDistortionCoefs) = distCoeffs.at<double>(2);
			Y(mTangentalDistortionCoefs) = distCoeffs.at<double>(3);
			if (distCoeffs.cols >= 5)
				mRadialDistortionCoefs.push_back(distCoeffs.at<double>(4));
			if (distCoeffs.cols >= 8)
			{
				mRadialDistortionCoefs.push_back(distCoeffs.at<double>(5));
				mRadialDistortionCoefs.push_back(distCoeffs.at<double>(6));
				mRadialDistortionCoefs.push_back(distCoeffs.at<double>(7));
			}
			if (distCoeffs.cols >= 12)
			{
				mThinPrismDistortionCoefs.push_back(distCoeffs.at<double>(8));
				mThinPrismDistortionCoefs.push_back(distCoeffs.at<double>(9));
				mThinPrismDistortionCoefs.push_back(distCoeffs.at<double>(10));
				mThinPrismDistortionCoefs.push_back(distCoeffs.at<double>(11));
			}
			if (distCoeffs.cols >= 14)
			{
				X(mTiltDistortionCoefs) = distCoeffs.at<double>(12);
				Y(mTiltDistortionCoefs) = distCoeffs.at<double>(13);
			}
			break;
		case CvDistortCoefSequence::K4:
			mRadialDistortionCoefs.push_back(distCoeffs.at<double>(0));
			mRadialDistortionCoefs.push_back(distCoeffs.at<double>(1));
			mRadialDistortionCoefs.push_back(distCoeffs.at<double>(2));
			mRadialDistortionCoefs.push_back(distCoeffs.at<double>(3));
			break;
	}

	X(mFov) = 2*atan(0.5/X(mFocalLengths)) * si::radians;
	Y(mFov) = 2*atan(0.5/Y(mFocalLengths)) * si::radians;
}

cv::Mat CameraProfile::GenerateCvCameraMatrix(vec<uint32_t, 2> sizeInPixels) const
{
	cv::Mat mat(3, 3, CV_64F);

	mat.at<double>(0, 0) = X(mFocalLengths) * X(sizeInPixels);
	mat.at<double>(0, 1) = 0;
	mat.at<double>(0, 2) = X(mPrincipalOffset) * X(sizeInPixels);
	mat.at<double>(1, 0) = 0;
	mat.at<double>(1, 1) = Y(mFocalLengths) * Y(sizeInPixels);
	mat.at<double>(1, 2) = Y(mPrincipalOffset) * Y(sizeInPixels);
	mat.at<double>(2, 0) = 0;
	mat.at<double>(2, 1) = 0;
	mat.at<double>(2, 2) = 1;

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
