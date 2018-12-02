#include "CameraSetInfo.hpp"

using namespace std;
using namespace Unicorn::Utils::Math;
using namespace Unicorn::Sdk::Simulator::detail;

CameraPlacement::CameraPlacement(const CameraPlacement &obj) :
	mCameraInfo(make_unique<CameraInfo>(*obj.mCameraInfo)),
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
	mRight(rightPlacement ? make_optional(*rightPlacement) : nullopt)
{
}
