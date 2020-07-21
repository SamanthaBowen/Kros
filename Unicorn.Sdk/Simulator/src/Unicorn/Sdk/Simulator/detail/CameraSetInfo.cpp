#include "CameraSetInfo.hpp"

#include <boost/qvm/quat_access.hpp>
#include <boost/qvm/quat_operations.hpp>
#include <opencv2/calib3d.hpp>
#include <INIReader.h>

#include <Unicorn/Xr/Reference/Metric.hpp>

using namespace std;
using namespace std::filesystem;
using namespace boost::qvm;
using namespace boost::units;
using namespace Unicorn::Utils::Geometry;

using namespace Unicorn::Xr::Reference;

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
	unique_ptr<CameraPlacement> &&rightPlacement,
	cv::Vec3d stereoTranslation,
	cv::Matx33d stereoRotation
) :
	mMono(monoPlacement ? make_optional(*monoPlacement) : nullopt),
	mLeft(leftPlacement ? make_optional(*leftPlacement) : nullopt),
	mRight(rightPlacement ? make_optional(*rightPlacement) : nullopt),
	mStereoTranslation(stereoTranslation),
	mStereoRotation(stereoRotation)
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
	// TODO: Set mStereoTranslation and mStereoRotation based on placement.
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

	pair<Pose, Pose> SplitPose(const Pose &rightOffset, Pose::Length rightFocalLength)
	{
		const auto &rightOrientationAxis = vec<double, 3> { X(rightOffset.Orientation), Y(rightOffset.Orientation), Z(rightOffset.Orientation) };
		const auto rightOrientationAngle = acos(S(rightOffset.Orientation)); // (2*acos(S(rightOffset.Orientation)))/2;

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
			(rightOffset.Position/2) - XY0(rightOrientation*rightImagePlaneOffset);

		const quat<double> leftOrientation =
			(mag(rightOrientationAxis) == 0.0) ?
				quat<double>(identity_quat<double>()) :
				quat<double>(normalized(rot_quat(rightOrientationAxis, -rightOrientationAngle)));

		return
			{
				Pose(-rightPosition, leftOrientation),
				Pose(rightPosition, rightOrientation)
			};
	}
}

CameraSetInfo CameraSetInfo::CreateFromZedConfig(const path &configPath, shared_ptr<Aux::Media::SourcePin> leftRawSource, shared_ptr<Aux::Media::SourcePin> rightRawSource)
{
	INIReader configReader = INIReader(string(configPath));

	constexpr auto width = 1280;
	constexpr auto height = 720;

	const auto lfx = configReader.GetReal("LEFT_CAM_HD", "fx", 1.0) / width;
	const auto lfy = configReader.GetReal("LEFT_CAM_HD", "fy", 1.0) / height;
	const auto lcx = configReader.GetReal("LEFT_CAM_HD", "cx", 0.0) / width;
	const auto lcy = configReader.GetReal("LEFT_CAM_HD", "cy", 0.0) / height;
	const auto lk1 = configReader.GetReal("LEFT_CAM_HD", "k1", 0.0);
	const auto lk2 = configReader.GetReal("LEFT_CAM_HD", "k2", 0.0);
	const auto lk3 = configReader.GetReal("LEFT_CAM_HD", "k3", 0.0);
	const auto lp1 = configReader.GetReal("LEFT_CAM_HD", "p1", 0.0);
	const auto lp2 = configReader.GetReal("LEFT_CAM_HD", "p2", 0.0);

	const auto rfx = configReader.GetReal("RIGHT_CAM_HD", "fx", 1.0) / width;
	const auto rfy = configReader.GetReal("RIGHT_CAM_HD", "fy", 1.0) / height;
	const auto rcx = configReader.GetReal("RIGHT_CAM_HD", "cx", 0.0) / width;
	const auto rcy = configReader.GetReal("RIGHT_CAM_HD", "cy", 0.0) / height;
	const auto rk1 = configReader.GetReal("RIGHT_CAM_HD", "k1", 0.0);
	const auto rk2 = configReader.GetReal("RIGHT_CAM_HD", "k2", 0.0);
	const auto rk3 = configReader.GetReal("RIGHT_CAM_HD", "k3", 0.0);
	const auto rp1 = configReader.GetReal("RIGHT_CAM_HD", "p1", 0.0);
	const auto rp2 = configReader.GetReal("RIGHT_CAM_HD", "p2", 0.0);

	/*
		By comparing a calibration file of a ZED Mini and using a ruler,
		it seems safe to assume that the file uses millimeters.
	*/
	const auto tx = configReader.GetReal("STEREO", "Baseline", 0.0) * mm;
	const auto ty = configReader.GetReal("STEREO", "TY", 0.0) * mm;
	const auto tz = configReader.GetReal("STEREO", "TZ", 0.0) * mm;

	const vec<Pose::Length, 3> position { tx, ty, tz };
	//const auto stereoTranslation =  cv::Vec3d { tx.value(), ty.value(), tz.value() };
	const auto stereoTranslation =  cv::Vec3d { 0, 0, 0 };

	/*
		Stereolab's ZED Opencv example uses Rodrigues rotation formula on these values, so
		presumably, this is the rotation vector θ*u where θ is the angle and u is the axis of rotation.
	*/
	const auto r =
		vec<double, 3>
		{
			configReader.GetReal("STEREO", "RX_HD", 0.0),
			configReader.GetReal("STEREO", "CV_HD", 0.0),
			configReader.GetReal("STEREO", "RZ_HD", 0.0)
		};
	cv::Matx33d stereoRotation;
	stereoRotation = cv::Matx33d::eye();
	//cv::Rodrigues(array<double, 3> { X(r), Y(r), Z(r) }, stereoRotation);
	const auto rAngle = mag(r);

	quat<double> orientation;

	if (rAngle == 0.0)
		orientation = identity_quat<double>();
	else
		orientation = rot_quat(r / rAngle, rAngle);

	const Pose rightOffset { position, orientation };
	const auto rightFocalLength = ( rfx + rfy )/2;

	// TODO: The direct conversion of the focal length/sensor size ratio to length makes no sense.
	const auto poses = SplitPose(rightOffset, Pose::Length::from_value(rightFocalLength));

	return
		CameraSetInfo
		(
			nullptr,
			make_unique<CameraPlacement>
			(
				make_unique<CameraInfo>
				(
					move(leftRawSource),
					CameraOrientation::Identity,
					CameraProfile
					(
						{ lfx, lfy }, { lcx, lcy }, { lk1, lk2, lk3 }, { lp1, lp2 }
					)
				),
				poses.first
			),
			make_unique<CameraPlacement>
			(
				make_unique<CameraInfo>
				(
					move(rightRawSource),
					CameraOrientation::Identity,
					CameraProfile
					(
						{ rfx, rfy }, { rcx, rcy }, { rk1, rk2, rk3 }, { rp1, rp2 }
					)
				),
				poses.second
			),
			stereoTranslation,
			stereoRotation
		);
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

	Pose rightPose2 = ToXrPose(homogeneous_inverse(ToBoostQvm(mStereoTranslation, mStereoRotation)));
	normalize(rightPose2.Orientation);

	MakeCameraPlacement(move(monoInfo), Pose(), mMono);

	if (rightInfo)
	{
		const auto rightFocalLength = ( X(rightInfo->GetProfile().GetFocalLengths()) + Y(rightInfo->GetProfile().GetFocalLengths()) )/2;

		const auto poses = SplitPose(rightPose2, rightFocalLength);

		MakeCameraPlacement(move(leftInfo), poses.first, mLeft);
		MakeCameraPlacement(move(rightInfo), poses.second, mRight);
	}
}
