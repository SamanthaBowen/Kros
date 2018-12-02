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
		auto camera = AddChildUnowned(make_unique<ArCamera>(cameraPlacement->GetCameraInfo()));
		camera->SetPose(cameraPlacement->GetPose());
		return camera;
	}
	else
		return nullptr;
}

void ArCameraSet::SetFindsChessboard(bool findsChessboard)
{
	if (findsChessboard)
	{
		if (mMono)
			mMono->mCalibrationHandler = bind(&ArCameraSet::FindChessboard, this, ref(*mMono), _1, _2);
		if (mLeft)
			mLeft->mCalibrationHandler = bind(&ArCameraSet::FindChessboard, this, ref(*mLeft), _1, _2);
		if (mRight)
			mRight->mCalibrationHandler = bind(&ArCameraSet::FindChessboard, this, ref(*mLeft), _1, _2);
	}
	else
	{
		if (mMono)
			mMono->mCalibrationHandler = nullptr;
		if (mLeft)
			mLeft->mCalibrationHandler = nullptr;
		if (mRight)
			mRight->mCalibrationHandler = nullptr;
	}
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

void ArCameraSet::FindChessboard(ArCamera &camera, cv::UMat &in, cv::UMat &out)
{
	const cv::Size chessboardPatternSize(6, 7);
	auto &foundChessboardCorners = camera.mFoundChessboardCorners;

	if (!foundChessboardCorners)
		foundChessboardCorners.emplace();

	if
	(
		cv::findChessboardCorners
		(
			in,
			chessboardPatternSize,
			*foundChessboardCorners,
			cv::CALIB_CB_ADAPTIVE_THRESH |
			cv::CALIB_CB_NORMALIZE_IMAGE |
			cv::CALIB_CB_FAST_CHECK
		)
	)
	{
		cv::Mat frameGray;
		cv::cvtColor(in, frameGray, cv::COLOR_BGR2GRAY);

		cv::cornerSubPix
		(
			frameGray,
			*foundChessboardCorners,
			cv::Size(11, 11),
			cv::Size(-1, -1),
			cv::TermCriteria(cv::TermCriteria::EPS + cv::TermCriteria::COUNT, 32, 0.001)
		);

		cv::drawChessboardCorners
		(
			out,
			chessboardPatternSize,
			*foundChessboardCorners,
			true
		);
	}
	else
		foundChessboardCorners = nullopt;
}
