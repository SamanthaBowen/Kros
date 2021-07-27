#include "ViewOpticalState.hpp"

#include <boost/qvm/swizzle.hpp>
#include <boost/qvm/mat_operations.hpp>
#include <boost/qvm/vec_access.hpp>
#include <boost/qvm/vec_mat_operations.hpp>

#include <opencv2/core.hpp>

using namespace std;
using namespace std::filesystem;
using namespace boost::qvm;
using namespace boost::units;
using namespace Kros::Utils::Geometry;
using namespace Kros::Aux::Media::Video::Optics;

namespace
{
	double GetOrZero(const cv::Mat &ocvMat, size_t index)
	{
		if (index < ocvMat.total())
			return ocvMat.at<double>(index);
		else
			return 0;
	}
}

ViewOpticalState ViewOpticalState::FromOpencvCalibrationFile(const path &filePath)
{
	const auto storage = cv::FileStorage(filePath.string(), cv::FileStorage::READ);

	cv::Size resolution;
	cv::Mat cameraMatrixStored;
	bool isFisheye;
	cv::Mat distCoeffs;

	if (!storage["cameraResolution"].isNone())
		storage["cameraResolution"] >> resolution;
	else if
	(
		!storage["image_width"].isNone() and
		!storage["image_height"].isNone()
	)
	{
		storage["image_width"] >> resolution.width;
		storage["image_height"] >> resolution.height;
	}
	else
		throw invalid_argument("Missing Camera Resolution");

	if (!storage["cameraMatrix"].isNone())
		storage["cameraMatrix"] >> cameraMatrixStored;
	else if (!storage["camera_matrix"].isNone())
		storage["camera_matrix"] >> cameraMatrixStored;
	else
		throw invalid_argument("Missing Camera Matrix");

	if (!storage["is_fisheye"].isNone())
		storage["is_fisheye"] >> isFisheye;
	else
		isFisheye = false;

	if (!storage["dist_coeffs"].isNone())
		storage["dist_coeffs"] >> distCoeffs;
	else if (!storage["distortion_coefficients"].isNone())
		storage["distortion_coefficients"] >> distCoeffs;
	else
		throw invalid_argument("Missing Distortion Coefficients");

	cameraMatrixStored.convertTo(cameraMatrixStored, CV_64F);
	distCoeffs.convertTo(distCoeffs, CV_64F);

	const cv::Matx33d cameraMatrix = cameraMatrixStored;

	// OpenCV matrix elements are addressed by row then column.
	const double focalLengthBySensorSizeX = cameraMatrix(0, 0) / resolution.width;
	const double skew = cameraMatrix(0, 1);
	const double principalOffsetBySensorSizeX = cameraMatrix(0, 2) / resolution.width - 0.5;
	
	if (skew != 0.0)
		throw logic_error("Internal Kros Error: Skew not yet supported.");

	if (cameraMatrix(1, 0) != 0.0)
		throw invalid_argument("Camera matrix has elements that are supposed to be zero, but aren't.");
	
	const double focalLengthBySensorSizeY = cameraMatrix(1, 1) / resolution.height;
	const double principalOffsetBySensorSizeY = -cameraMatrix(1, 2) / resolution.height + 0.5;

	if (cameraMatrix(2, 0) != 0.0)
		throw invalid_argument("Camera matrix has elements that are supposed to be zero, but aren't.");
	if (cameraMatrix(2, 1) != 0.0)
		throw invalid_argument("Camera matrix has elements that are supposed to be zero, but aren't.");
	if (cameraMatrix(2, 2) != 1.0)
		throw invalid_argument("Camera matrix has an element that is supposed to be one, but isn't.");

	if (isFisheye)
		throw logic_error("Internal Kros Error: Fisheye Calibration Files not yet supported.");
	else
	{
		vector<double> radialNumerator;
		vec<double, 2> tangential;
		vector<double> radialDenominator;
		vector<vec<double, 2>> thinPrism;
		vec<quantity<si::plane_angle>, 2> tilt;

		if (distCoeffs.cols > 0)
			radialNumerator.emplace_back(distCoeffs.at<double>(0));
		if (distCoeffs.cols > 1)
			radialNumerator.emplace_back(distCoeffs.at<double>(1));

		// TODO: Does Y(tangential) need to be negated?
		X(tangential) = GetOrZero(distCoeffs, 2);
		Y(tangential) = GetOrZero(distCoeffs, 3);

		if (distCoeffs.cols > 4)
			radialNumerator.emplace_back(distCoeffs.at<double>(4));

		if (distCoeffs.cols > 5)
			radialDenominator.emplace_back(distCoeffs.at<double>(5));
		if (distCoeffs.cols > 6)
			radialDenominator.emplace_back(distCoeffs.at<double>(6));
		if (distCoeffs.cols > 7)
			radialDenominator.emplace_back(distCoeffs.at<double>(7));

		if (distCoeffs.cols > 9)
			thinPrism.emplace_back(vec<double, 2> { distCoeffs.at<double>(8), distCoeffs.at<double>(9) });
		if (distCoeffs.cols > 11)
			thinPrism.emplace_back(vec<double, 2> { distCoeffs.at<double>(10), distCoeffs.at<double>(11) });

		X(tilt) = quantity<si::plane_angle>::from_value(GetOrZero(distCoeffs, 12));
		Y(tilt) = quantity<si::plane_angle>::from_value(GetOrZero(distCoeffs, 13));

		return
			GetRectilinearState
			(
				vec<double, 2> { focalLengthBySensorSizeX, focalLengthBySensorSizeY },
				vec<double, 2> { principalOffsetBySensorSizeX, principalOffsetBySensorSizeY },
				// TODO: Pass fallback through FromOpencvCalibrationFile, or modify result of FromOpencvCalibrationFile?
				LensDistortion
				(
					LensRadialDistortion(move(radialNumerator), move(radialDenominator)),
					tangential,
					LensThinPrismDistortion(move(thinPrism)),
					tilt
				)
			);
	}
}

ViewOpticalState ViewOpticalState::GetRectilinearState
(
	vec<double, 2> focalLengthBySensorSize,
	vec<double, 2> principalOffsetBySensorSize
)
{
	return
		ViewOpticalState
		(
			focalLengthBySensorSize,
			principalOffsetBySensorSize,
			Projection::Rectilinear,
			nullopt
		);
}

ViewOpticalState ViewOpticalState::GetRectilinearState
(
	vec<double, 2> focalLengthBySensorSize,
	vec<double, 2> principalOffsetBySensorSize,
	optional<vec<Length, 2>> sensorSize
)
{
	return
		ViewOpticalState
		(
			focalLengthBySensorSize,
			principalOffsetBySensorSize,
			Projection::Rectilinear,
			sensorSize
		);
}

ViewOpticalState ViewOpticalState::GetRectilinearState
(
	vec<double, 2> focalLengthBySensorSize,
	vec<double, 2> principalOffsetBySensorSize,
	Length focalLength
)
{
	return
		ViewOpticalState
		(
			focalLengthBySensorSize, principalOffsetBySensorSize,
			Projection::Rectilinear,
			focalLength
		);
}

ViewOpticalState ViewOpticalState::GetRectilinearState
(
	vec<double, 2> focalLengthBySensorSize,
	vec<double, 2> principalOffsetBySensorSize,
	optional<LensDistortion> lensDistortion
)
{
	return
		ViewOpticalState
		(
			focalLengthBySensorSize,
			principalOffsetBySensorSize,
			Projection::Rectilinear,
			nullopt,
			move(lensDistortion)
		);
}

ViewOpticalState ViewOpticalState::GetRectilinearState
(
	vec<double, 2> focalLengthBySensorSize,
	vec<double, 2> principalOffsetBySensorSize,
	optional<vec<Length, 2>> sensorSize,
	optional<LensDistortion> lensDistortion
)
{
	return
		ViewOpticalState
		(
			focalLengthBySensorSize,
			principalOffsetBySensorSize,
			Projection::Rectilinear,
			sensorSize,
			move(lensDistortion)
		);
}

ViewOpticalState ViewOpticalState::GetRectilinearState
(
	vec<double, 2> focalLengthBySensorSize,
	vec<double, 2> principalOffsetBySensorSize,
	Length focalLength,
	optional<LensDistortion> lensDistortion
)
{
	return
		ViewOpticalState
		(
			focalLengthBySensorSize, principalOffsetBySensorSize,
			Projection::Rectilinear,
			focalLength,
			move(lensDistortion)
		);
}

ViewOpticalState ViewOpticalState::GetFallbackRectilinearState()
{
	return
		GetRectilinearState
		(
			vec<double, 2> { 1, 1 },
			vec<double, 2> { 0, 0 }
		);
}

ViewOpticalState::ViewOpticalState
(
	vec<double, 2> focalLengthBySensorSize,
	vec<double, 2> principalOffsetBySensorSize,
	Projection projection,
	optional<vec<Length, 2>> sensorSize
) :
	mFocalLengthsBySensorSize(focalLengthBySensorSize),
	mPrincipalOffsetBySensorSize(principalOffsetBySensorSize),
	mProjection(projection),
	mSensorSize(sensorSize)
{
}

ViewOpticalState::ViewOpticalState
(
	vec<double, 2> focalLengthBySensorSize,
	vec<double, 2> principalOffsetBySensorSize,
	Projection projection,
	optional<vec<Length, 2>> sensorSize,
	optional<LensDistortion> lensDistortion
) :
	mFocalLengthsBySensorSize(focalLengthBySensorSize),
	mPrincipalOffsetBySensorSize(principalOffsetBySensorSize),
	mProjection(projection),
	mSensorSize(sensorSize),
	mLensDistortion(move(lensDistortion))
{
}

ViewOpticalState::ViewOpticalState
(
	vec<double, 2> focalLengthBySensorSize,
	vec<double, 2> principalOffsetBySensorSize,
	Projection projection,
	Length focalLength
) :
	mFocalLengthsBySensorSize(focalLengthBySensorSize),
	mPrincipalOffsetBySensorSize(principalOffsetBySensorSize),
	mProjection(projection),
	mSensorSize(boost::qvm::vec<Length, 2> { focalLength / X(mFocalLengthsBySensorSize), focalLength / Y(mFocalLengthsBySensorSize) })
{
}

ViewOpticalState::ViewOpticalState
(
	vec<double, 2> focalLengthBySensorSize,
	vec<double, 2> principalOffsetBySensorSize,
	Projection projection,
	Length focalLength,
	optional<LensDistortion> lensDistortion
) :
	mFocalLengthsBySensorSize(focalLengthBySensorSize),
	mPrincipalOffsetBySensorSize(principalOffsetBySensorSize),
	mProjection(projection),
	mSensorSize(boost::qvm::vec<Length, 2> { focalLength / X(mFocalLengthsBySensorSize), focalLength / Y(mFocalLengthsBySensorSize) }),
	mLensDistortion(move(lensDistortion))
{
}

#include <iostream>
#include <boost/units/systems/angle/degrees.hpp>

Fov ViewOpticalState::GetFov() const
{
	// r = Size/2 +- Offset
	// r/Size = 1/2 +- Offset/Size = 0.5 +- mPrincipalOffsetBySensorSize
	// r/f = r/(mFocalLengthsBySensorSize*Size) = (r/Size)/mFocalLengthsBySensorSize = (0.5 +- mPrincipalOffsetBySensorSize)/mFocalLengthsBySensorSize
	double leftBySensorSize = (-0.5 - X(mPrincipalOffsetBySensorSize))/X(mFocalLengthsBySensorSize);
	double rightBySensorSize = (0.5 - X(mPrincipalOffsetBySensorSize))/X(mFocalLengthsBySensorSize);
	double topBySensorSize = (0.5 - Y(mPrincipalOffsetBySensorSize))/Y(mFocalLengthsBySensorSize);
	double bottomBySensorSize = (-0.5 - Y(mPrincipalOffsetBySensorSize))/Y(mFocalLengthsBySensorSize);

	switch (GetProjection())
	{
		case Projection::Rectilinear:
			// r = f * tan(θ)
			// θ = atan(r/f)
			return
				Fov
				(
					atan(leftBySensorSize) * si::radians,
					atan(rightBySensorSize) * si::radians,
					atan(topBySensorSize) * si::radians,
					atan(bottomBySensorSize) * si::radians
				);
			break;
		case Projection::Equidistance:
			// r = f * θ
			// θ = r/f
			return
				Fov
				(
					leftBySensorSize * si::radians,
					rightBySensorSize * si::radians,
					topBySensorSize * si::radians,
					bottomBySensorSize * si::radians
				);
			break;
		case Projection::Stereographic:
		case Projection::Equisolid:
		case Projection::Orthographic:
			// TODO: Implement.
			throw logic_error("Internal Kros Error: Projection not yet supported.");
			break;
	}

	throw logic_error("Invalid projection.");
}

optional<ViewOpticalState::Length> ViewOpticalState::GetFocalLength() const
{
	if (mSensorSize)
	{
		return
		(
			X(*mSensorSize) * X(mFocalLengthsBySensorSize) +
			Y(*mSensorSize) * Y(mFocalLengthsBySensorSize)
		) / 2;
	}
	else
		return nullopt;
}

Ray ViewOpticalState::GetProjectionRay(vec<double, 2> normalizedImageCoordinates) const
{
	if (GetLensDistortion())
		throw logic_error("Internal Kros Error: Lens distortion correction not yet supported.");

	const vec<double, 3> normalizedImageCoordinates3d = { X(normalizedImageCoordinates), Y(normalizedImageCoordinates), -1 };

	switch (GetProjection())
	{
		case Projection::Rectilinear:
			// r = f * tan(θ)
			// θ = atan(r/f)
			return
				Ray(vec<double, 3>(XYZ(inverse(GetFov().GetIntrinsicCameraMatrix()) * XYZ1(normalizedImageCoordinates3d))));
			break;
		case Projection::Equidistance:
			// r = f * θ
			// θ = r/f
			throw logic_error("Internal Kros Error: Projection not yet supported.");
			break;
		case Projection::Stereographic:
		case Projection::Equisolid:
			// TODO: Implement.
			throw logic_error("Internal Kros Error: Projection not yet supported.");
			break;
		case Projection::Orthographic:
			// TODO: Is ray direction always (0, 0, -1) for Orthographic?
			throw logic_error("Internal Kros Error: Projection not yet supported.");
			break;
	}

	throw logic_error("Invalid projection.");
}

vec<ViewOpticalState::Length, 3> ViewOpticalState::GetProjectionPoint(vec<double, 3> normalizedImageCoordinates) const
{
	if (GetLensDistortion())
		throw logic_error("Internal Kros Error: Lens distortion correction not yet supported.");

	switch (GetProjection())
	{
		case Projection::Rectilinear:
		{
			// r = f * tan(θ)
			// θ = atan(r/f)
			vec<double, 4> transformedNormalizedPoint4d = inverse(GetFov().GetIntrinsicCameraMatrix()) * XYZ1(normalizedImageCoordinates);
			vec<double, 3> transformedNormalizedPoint = XYZ(transformedNormalizedPoint4d);
			return
				transformedNormalizedPoint * GetFocalLength().value();
		}
			break;
		case Projection::Equidistance:
		case Projection::Stereographic:
		case Projection::Equisolid:
		case Projection::Orthographic:
			// TODO: Implement.
			throw logic_error("Internal Kros Error: Given projection not yet supported.");
			break;
	}

	throw logic_error("Invalid projection.");
}

vec<double, 2> ViewOpticalState::GetProjectedImageCoordinates(vec<quantity<si::length>, 3> point) const
{
	if (GetLensDistortion())
		throw logic_error("Internal Kros Error: Lens distortion correction not yet supported.");

	switch (GetProjection())
	{
		case Projection::Rectilinear:
			{
				// r = f * tan(θ)
				// θ = atan(r/f)
				const vec<double, 4> pointProjected = XY11(point / -Z(point));
				vec<double, 3> imageCoordinates = XYZ(GetFov().GetIntrinsicCameraMatrix() * pointProjected);
				return XY(imageCoordinates) / Z(imageCoordinates);
			}
			break;
		case Projection::Equidistance:
			// r = f * θ
			// θ = r/f
			throw logic_error("Internal Kros Error: Projection not yet supported.");
			break;
		case Projection::Stereographic:
		case Projection::Equisolid:
			// TODO: Implement.
			throw logic_error("Internal Kros Error: Projection not yet supported.");
			break;
		case Projection::Orthographic:
			// TODO: Implement.
			throw logic_error("Internal Kros Error: Projection not yet supported.");
			break;
	}

	throw logic_error("Invalid projection.");
}
