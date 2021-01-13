#include "CameraProfile.hpp"

#include <boost/qvm/vec_access.hpp>
#include <boost/qvm/vec_operations.hpp>

using namespace std;
using namespace std::filesystem;
using namespace boost::qvm;
using namespace boost::units;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Sdk::Simulator;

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
	mThinPrismDistortionCoefs.resize(2, vec<double, 2> { 0.0, 0.0 });
	X(mTiltDistortionCoefs)			= 0.0;
	Y(mTiltDistortionCoefs)			= 0.0;

	X(mFocalLengths) = 1.0;
	Y(mFocalLengths) = 1.0;

	X(mFov) = 2*atan(0.5/X(mFocalLengths)) * si::radians;
	Y(mFov) = 2*atan(0.5/Y(mFocalLengths)) * si::radians;
}

CameraProfile::CameraProfile
(
	vec<double, 2> focalLengths,
	vec<double, 2> principalOffset,
	vector<double> radialDistortionCoefs,
	vec<double, 2> tangentalDistortion
) :
	mFocalLengths(focalLengths),
	mPrincipalOffset(principalOffset),
	mRadialDistortionCoefs(move(radialDistortionCoefs)),
	mTangentalDistortionCoefs(tangentalDistortion)
{
	if (mRadialDistortionCoefs.size() < 6)
		mRadialDistortionCoefs.resize(6, 0.0);

	mThinPrismDistortionCoefs.resize(2, vec<double, 2> { 0.0, 0.0 });
	X(mTiltDistortionCoefs)			= 0.0;
	Y(mTiltDistortionCoefs)			= 0.0;

	X(mFov) = 2*atan(0.5/X(mFocalLengths)) * si::radians;
	Y(mFov) = 2*atan(0.5/Y(mFocalLengths)) * si::radians;
}

CameraProfile::CameraProfile(const path &calibrationFilePath) :
	CameraProfile(cv::FileStorage(calibrationFilePath.string(), cv::FileStorage::READ))
{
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

	auto coefsSequence = CvDistortCoefSequence::K2P2K6S4Tau2;

	if (!calibrationFile["fisheye_model"].isNone())
	{
		bool fisheyeModel;
		calibrationFile["fisheye_model"] >> fisheyeModel;

		if (fisheyeModel)
			coefsSequence = CvDistortCoefSequence::K4;
	}

	Initialize(cameraResolution, coefsSequence, CameraOrientation::Identity, cv::Matx33d(cameraMatrix), distCoeffs);
}

CameraProfile::CameraProfile
(
	cv::Size cameraResolution,
	CvDistortCoefSequence coefSequence,
	CameraOrientation orientation,
	const cv::Matx33d &cameraMatrix,
	const cv::Mat &distCoeffs
)
{
	Initialize(cameraResolution, coefSequence, orientation, cameraMatrix, distCoeffs);
}

void CameraProfile::Initialize
(
	cv::Size cameraResolution,
	CvDistortCoefSequence coefSequence,
	CameraOrientation orientation,
	const cv::Matx33d &cameraMatrix,
	const cv::Mat &distCoeffs
)
{
	mRadialDistortionCoefs.resize(6, 0.0);
	X(mTangentalDistortionCoefs) = 0.0;
	Y(mTangentalDistortionCoefs) = 0.0;
	mThinPrismDistortionCoefs.resize(2, vec<double, 2> { 0.0, 0.0 });
	X(mTiltDistortionCoefs) = 0.0;
	Y(mTiltDistortionCoefs) = 0.0;

	X(mFocalLengths) = cameraMatrix(0, 0) / cameraResolution.width;
	AssertCameraMatElementConstant(cameraMatrix(0, 1), 0);
	X(mPrincipalOffset) = cameraMatrix(0, 2) / cameraResolution.width;

	AssertCameraMatElementConstant(cameraMatrix(1, 0), 0);
	Y(mFocalLengths) = cameraMatrix(1, 1) / cameraResolution.height;
	Y(mPrincipalOffset) = cameraMatrix(1, 2) / cameraResolution.height;

	AssertCameraMatElementConstant(cameraMatrix(2, 0), 0);
	AssertCameraMatElementConstant(cameraMatrix(2, 1), 0);
	AssertCameraMatElementConstant(cameraMatrix(2, 2), 1);

	switch (coefSequence)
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
				X(mThinPrismDistortionCoefs[0]) = distCoeffs.at<double>(8);
				X(mThinPrismDistortionCoefs[1]) = distCoeffs.at<double>(9);
				Y(mThinPrismDistortionCoefs[0]) = distCoeffs.at<double>(10);
				Y(mThinPrismDistortionCoefs[1]) = distCoeffs.at<double>(11);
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

	// If matrix and distortion were obtained after orientation was applied, we need to unapply it.
	switch (orientation)
	{
		case CameraOrientation::Identity:
			break;
		case CameraOrientation::_180DegreesCc:
			// TODO: Should Principal point range -1, 0, 1 instead of 0, 0.5, 1.
			mPrincipalOffset = vec<double, 2> { 1.0 } - mPrincipalOffset;
			mTangentalDistortionCoefs = -mTangentalDistortionCoefs;

			for (auto &coef : mThinPrismDistortionCoefs)
				coef = -1.0*coef;

			mTiltDistortionCoefs = -mTiltDistortionCoefs;
			break;
		case CameraOrientation::_90DegreesCc:
		case CameraOrientation::_270DegreesCc:
			throw logic_error("Sideways not yet supported.");
			break;
	}

	X(mFov) = 2*atan(0.5/X(mFocalLengths)) * si::radians;
	Y(mFov) = 2*atan(0.5/Y(mFocalLengths)) * si::radians;
}

void CameraProfile::Save
(
	cv::FileStorage &calibrationFile,
	cv::Size cameraResolution,
	CvDistortCoefSequence distortCoefSequence
)
{
	const vec<uint32_t, 2> resolutionQvm { uint32_t(cameraResolution.width), uint32_t(cameraResolution.height) };

	calibrationFile << "cameraResolution" << cameraResolution;
	calibrationFile << "cameraMatrix" << GenerateCvCameraMatrix(resolutionQvm, CameraOrientation::Identity);
	calibrationFile << "dist_coeffs" << GenerateCvDistortionCoefficents(distortCoefSequence, CameraOrientation::Identity);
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
	double principalOffsetPixelsX = X(mPrincipalOffset) * X(sizeInPixels);
	double principalOffsetPixelsY = Y(mPrincipalOffset) * Y(sizeInPixels);

	switch (orientation)
	{
		case CameraOrientation::Identity:
		case CameraOrientation::_180DegreesCc:
			break;
		case CameraOrientation::_90DegreesCc:
		case CameraOrientation::_270DegreesCc:
			swap(focalLengthX, focalLengthY);
			swap(principalOffsetPixelsX, principalOffsetPixelsY);
			throw logic_error("Sideways not yet supported.");
			break;
	}

	switch (orientation)
	{
		case CameraOrientation::Identity:
			break;
		case CameraOrientation::_180DegreesCc:
			principalOffsetPixelsX = X(sizeInPixels) - principalOffsetPixelsX;
			principalOffsetPixelsY = Y(sizeInPixels) - principalOffsetPixelsY;
			break;
		case CameraOrientation::_90DegreesCc:
		case CameraOrientation::_270DegreesCc:
			throw logic_error("Sideways not yet supported.");
			break;
	}

	mat.at<double>(0, 0) = focalLengthX;
	mat.at<double>(0, 1) = 0;
	mat.at<double>(0, 2) = principalOffsetPixelsX;
	mat.at<double>(1, 0) = 0;
	mat.at<double>(1, 1) = focalLengthY;
	mat.at<double>(1, 2) = principalOffsetPixelsY;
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
	// Radial does not need to be adjusted based on orientation.
	const double radial0 = mRadialDistortionCoefs.at(0);
	const double radial1 = mRadialDistortionCoefs.at(1);
	
	double tangentalX = X(mTangentalDistortionCoefs);
	double tangentalY = Y(mTangentalDistortionCoefs);
	
	// TODO: Adjust Thin Prism coefficients.
	double thinPrismX0 = X(mThinPrismDistortionCoefs.at(0));
	double thinPrismX1 = X(mThinPrismDistortionCoefs.at(1));
	double thinPrismY0 = Y(mThinPrismDistortionCoefs.at(0));
	double thinPrismY1 = Y(mThinPrismDistortionCoefs.at(1));
	
	double tiltX = X(mTiltDistortionCoefs);
	double tiltY = Y(mTiltDistortionCoefs);
	
	switch (orientation)
	{
		case CameraOrientation::Identity:
			break;
		case CameraOrientation::_180DegreesCc:
			tangentalX = -tangentalX;
			tangentalY = -tangentalY;
			thinPrismX0 = -thinPrismX0;
			thinPrismX1 = -thinPrismX1;
			thinPrismY0 = -thinPrismY0;
			thinPrismY1 = -thinPrismY1;
			tiltX = -tiltX;
			tiltY = -tiltY;
			break;
		case CameraOrientation::_90DegreesCc:
		case CameraOrientation::_270DegreesCc:
			throw logic_error("Sideways not yet supported.");
			break;
	}

	switch (coefs)
	{
		case CvDistortCoefSequence::K2P2:
			return
				cv::Mat
				(
					{
						radial0,
						radial1,
						tangentalX,
						tangentalY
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
						tangentalX,
						tangentalY,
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
						tangentalX,
						tangentalY,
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
						tangentalX,
						tangentalY,
						mRadialDistortionCoefs.at(2),
						mRadialDistortionCoefs.at(3),
						mRadialDistortionCoefs.at(4),
						mRadialDistortionCoefs.at(5),
						thinPrismX0,
						thinPrismX1,
						thinPrismY0,
						thinPrismY1
					}
				);
		case CvDistortCoefSequence::K2P2K6S4Tau2:
			return
				cv::Mat
				(
					{
						mRadialDistortionCoefs.at(0),
						mRadialDistortionCoefs.at(1),
						tangentalX,
						tangentalY,
						mRadialDistortionCoefs.at(2),
						mRadialDistortionCoefs.at(3),
						mRadialDistortionCoefs.at(4),
						mRadialDistortionCoefs.at(5),
						thinPrismX0,
						thinPrismX1,
						thinPrismY0,
						thinPrismY1,
						tiltX,
						tiltY
					}
				);
	}

	throw invalid_argument("Invalid Enum Value");
}
