#include "CameraSetInfo.hpp"

#include <boost/qvm/quat_access.hpp>
#include <boost/qvm/quat_operations.hpp>

using namespace std;
using namespace std::filesystem;
using namespace boost::qvm;
using namespace boost::units;
using namespace Unicorn::Utils::Math;

using namespace Unicorn::Sdk::Simulator;
using namespace Unicorn::Sdk::Simulator::detail;

#include "OpencvConvert.hpp"

CameraPlacement::CameraPlacement(const CameraPlacement &obj) :
	mCameraInfo(make_unique<CameraInfo>(*obj.mCameraInfo)),
	mPose(obj.mPose)
{
}

CameraPlacement::CameraPlacement(CameraPlacement &&obj) :
	mCameraInfo(move(obj.mCameraInfo)),
	mPose(obj.mPose)
{
}

CameraPlacement::CameraPlacement(unique_ptr<CameraInfo> &&cameraInfo, const Pose &pose) :
	mCameraInfo(move(cameraInfo)),
	mPose(pose)
{
}

CameraSetInfo::CameraSetInfo
(
	unique_ptr<CameraPlacement> &&monoPlacement,
	unique_ptr<CameraPlacement> &&leftPlacement,
	unique_ptr<CameraPlacement> &&rightPlacement
) :
	mMono(monoPlacement ? make_optional(*monoPlacement) : nullopt),
	mLeft(leftPlacement ? make_optional(*leftPlacement) : nullopt),
	mRight(rightPlacement ? make_optional(*rightPlacement) : nullopt),
	mStereoTranslation(0, 0, 0),
	mStereoRotation(cv::Matx33d::eye())
{
}

namespace
{
	void MakeCameraPlacement(unique_ptr<CameraInfo> &&cameraInfo, const Pose &pose, optional<CameraPlacement> &out)
	{
		if (cameraInfo)
			out.emplace(move(cameraInfo), pose);
		else
			out = nullopt;
	}
}

CameraSetInfo::CameraSetInfo
(
	const path &profilePath,
	std::unique_ptr<CameraInfo> &&monoInfo,
	std::unique_ptr<CameraInfo> &&leftInfo,
	std::unique_ptr<CameraInfo> &&rightInfo
)
{
	cv::FileStorage calibrationFile(profilePath.string(), cv::FileStorage::READ);

	cv::Matx33d essential;

	if (!calibrationFile["essential"].isNone())
		calibrationFile["essential"] >> essential;
	else
		throw invalid_argument("Missing Essential Matrix");

	if (!calibrationFile["translation"].isNone())
		calibrationFile["translation"] >> mStereoTranslation;
	else
		throw invalid_argument("Missing Translation Vector");

	if (!calibrationFile["rotation"].isNone())
		calibrationFile["rotation"] >> mStereoRotation;
	else
		throw invalid_argument("Missing Rotation Matrix");

	Pose rightPose2 = ToXrPose(ToOgre(mStereoTranslation, mStereoRotation).inverse());
	normalize(rightPose2.Orientation);

	const auto &rightOrientationAxis = vec<double, 3> { X(rightPose2.Orientation), Y(rightPose2.Orientation), Z(rightPose2.Orientation) };
	const auto rightOrientationAngle = acos(S(rightPose2.Orientation)); // (2*acos(S(rightPose2.Orientation)))/2;

	MakeCameraPlacement(move(monoInfo), Pose(), mMono);

	if (rightInfo)
	{
		const auto rightFocalLength = ( X(rightInfo->GetProfile().GetFocalLengths()) + Y(rightInfo->GetProfile().GetFocalLengths()) )/2;
		
		const auto rightImagePlaneOffset =
			vec<Pose::Length, 3>
			{
				Pose::Length::from_value(0),
				Pose::Length::from_value(0),
				rightFocalLength
			};
		
		const quat<double> rightOrientation =
			(mag(rightOrientationAxis) == 0.0) ?
				quat<double>(identity_quat<double>()) :
				quat<double>(normalized(rot_quat(rightOrientationAxis, rightOrientationAngle)));
		
		const auto rightPosition =
			(rightPose2.Position/2) - XY0(rightOrientation*rightImagePlaneOffset);

		const quat<double> leftOrientation =
			(mag(rightOrientationAxis) == 0.0) ?
				quat<double>(identity_quat<double>()) :
				quat<double>(normalized(rot_quat(rightOrientationAxis, -rightOrientationAngle)));
		
		const auto leftPose = Pose(-rightPosition, leftOrientation);
		const auto rightPose = Pose(rightPosition, rightOrientation);

		MakeCameraPlacement(move(leftInfo), leftPose, mLeft);
		MakeCameraPlacement(move(rightInfo), rightPose, mRight);
	}
}
