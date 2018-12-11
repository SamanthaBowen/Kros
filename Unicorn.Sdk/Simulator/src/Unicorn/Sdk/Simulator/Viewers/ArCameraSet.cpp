#define BOOST_BIND_NO_PLACEHOLDERS

#include "ArCameraSet.hpp"

#include <opencv2/core/ocl.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/videoio.hpp>
#include <opencv2/calib3d.hpp>

#include <Unicorn/Xr/Reference/Metric.hpp>

using namespace std;
using namespace std::placeholders;
using namespace Unicorn::Xr::Reference;

using namespace Unicorn::Sdk::Simulator::detail;
using namespace Unicorn::Sdk::Simulator::Viewers;

ArCameraSet::ArCameraSet(std::unique_ptr<CameraSetInfo> &&info) :
	mInfo(move(info)),
	mMono(CreateCameraUnowned(mInfo->GetMonoPlacement())),
	mLeft(CreateCameraUnowned(mInfo->GetLeftPlacement())),
	mRight(CreateCameraUnowned(mInfo->GetRightPlacement()))
{
}

unique_ptr<ArCamera> ArCameraSet::CreateCameraUnowned(const optional<CameraPlacement> &cameraPlacement)
{
	if (cameraPlacement)
	{
		auto camera = AddChildUnowned(unique_ptr<ArCamera>(new ArCamera(this, cameraPlacement->GetCameraInfo())));
		camera->SetPose(cameraPlacement->GetPose());
		return camera;
	}
	else
		return nullptr;
}

ArCamera *ArCameraSet::GetMonoCamera() const
{
	return mMono.get();
}

ArCamera *ArCameraSet::GetLeftCamera() const
{
	return mLeft.get();
}

ArCamera *ArCameraSet::GetRightCamera() const
{
	return mRight.get();
}

void ArCameraSet::SetCalibrationHandler(function<bool(ArCamera &camera, cv::UMat &in, cv::UMat &out)> &&handler)
{
	mCalibrationHandler = move(handler);
}

void ArCameraSet::Update()
{
	bool monoReady = mMono ? true : false;
	bool leftReady = mLeft ? true : false;
	bool rightReady = mRight ? true : false;

	if (monoReady)
		monoReady &= mMono->Grab();
	if (leftReady)
		leftReady &= mLeft->Grab();
	if (rightReady)
		rightReady &= mRight->Grab();

	if (monoReady)
		monoReady &= mMono->Retrieve();
	if (leftReady)
		leftReady &= mLeft->Retrieve();
	if (rightReady)
		rightReady &= mRight->Retrieve();

	cv::ocl::finish();

	if (monoReady)
		mMono->Update();
	if (leftReady)
		mLeft->Update();
	if (rightReady)
		mRight->Update();
}

namespace
{
	bool PrepareCameraForRendering(const unique_ptr<ArCamera> &camera, bool overlayVisible)
	{
		if (camera)
		{
			camera->PrepareForRendering(overlayVisible);
			return true;
		}
		else
			return false;
	}
}

void ArCameraSet::PrepareForRendering(StereoChannel channel)
{
	switch (channel)
	{
		case StereoChannel::Mono:
		{
			if (PrepareCameraForRendering(mMono, true))
				PrepareCameraForRendering(mRight, false);
			else
				PrepareCameraForRendering(mRight, true);

			PrepareCameraForRendering(mLeft, false);
		}
			break;
		case StereoChannel::Left:
		{
			if (PrepareCameraForRendering(mLeft, true))
				PrepareCameraForRendering(mMono, false);
			else
				PrepareCameraForRendering(mMono, true);

			PrepareCameraForRendering(mRight, false);
		}
			break;
		case StereoChannel::Right:
		{
			if (PrepareCameraForRendering(mRight, true))
				PrepareCameraForRendering(mMono, false);
			else
				PrepareCameraForRendering(mRight, true);

			PrepareCameraForRendering(mLeft, false);
		}
			break;
	}
}

bool ArCameraSet::HandleCalibration(ArCamera &camera, cv::UMat &in, cv::UMat &out)
{
	if (mCalibrationHandler)
		return mCalibrationHandler(camera, in, out);
	else
		return false;
}
