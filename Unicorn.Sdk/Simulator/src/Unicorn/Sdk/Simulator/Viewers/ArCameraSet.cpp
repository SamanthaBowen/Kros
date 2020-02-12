#define BOOST_BIND_NO_PLACEHOLDERS

#include "ArCameraSet.hpp"

#include <opencv2/core/ocl.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/videoio.hpp>
#include <opencv2/calib3d.hpp>

#include <Unicorn/Aux/Media/Filters/Queue.hpp>
#include <Unicorn/Xr/Reference/Metric.hpp>

using namespace std;
using namespace std::chrono;
using namespace std::placeholders;

using namespace boost::qvm;
using namespace boost::units;

using namespace Unicorn::Aux::Media;
using namespace Unicorn::Aux::Media::Video;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Reference;

using namespace Unicorn::Sdk::Simulator::detail;
using namespace Unicorn::Sdk::Simulator::Viewers;

ArCameraSet::ArCameraSet(std::unique_ptr<CameraSetInfo> &&info) :
	mInfo(move(info)),
	mMono(CreateCameraUnowned(mInfo->GetMonoPlacement())),
	mLeft(CreateCameraUnowned(mInfo->GetLeftPlacement())),
	mRight(CreateCameraUnowned(mInfo->GetRightPlacement())),
	mFrameReady(false),
	mFramerateActualInHz(0),
	mIsDestructing(false)
{
	/*
	if (mLeft and mRight)
	{
		vector<unique_ptr<InStream>> unsyncedInputs;
		
		unsyncedInputs.push_back(make_shared<OpencvCodec>()->OpenRead(mLeft->mVideoSource.OpenRead()));
		unsyncedInputs.push_back(make_shared<OpencvCodec>()->OpenRead(mRight->mVideoSource.OpenRead()));

		if (mMono)
			unsyncedInputs.push_back(make_shared<OpencvCodec>()->OpenRead(mMono->mVideoSource.OpenRead()));

		auto inputs = mFrameSync.Syncronize(move(unsyncedInputs));
		mLeft->mVideoInput = move(inputs[0]);
		mRight->mVideoInput = move(inputs[1]);

		if (mMono)
			mMono->mVideoInput = move(inputs[2]);
	}
	else
	*/

	OpenCameraStream(mMono);
	OpenCameraStream(mLeft);
	OpenCameraStream(mRight);

	mFrameRetrievalThread = thread(&ArCameraSet::HandleFrameRetrievalThread, this);
}

ArCameraSet::~ArCameraSet()
{
	mIsDestructing = true;
}

unique_ptr<ArCamera> ArCameraSet::CreateCameraUnowned(const optional<CameraPlacement> &cameraPlacement)
{
	if (cameraPlacement)
	{
		auto camera = AddChildUnowned(unique_ptr<ArCamera>(new ArCamera(this, cameraPlacement->GetCameraInfo())));

		Pose pose = cameraPlacement->GetPose();
		pose.Orientation = identity_quat<double>();
		camera->SetPose(pose);

		return camera;
	}
	else
		return nullptr;
}

void ArCameraSet::OpenCameraStream(const unique_ptr<ArCamera> &camera)
{
	if (camera)
	{
		camera->mVideoInput =
			camera->mVideoPostFilterGauge.Connect
			(
				make_shared<Filters::Queue>(4, Filters::QueueFilledBehavior::DropOldest)->Connect
				(
					camera->mVideoPreFilterGauge.Connect
					(
						camera->mVideoSource
					)
				)
			)->Open();
	}
}

ArCameraSet::Frequency ArCameraSet::GetPossibleFramerate() const
{
	Frequency framerate =
		Frequency::from_value(numeric_limits<double>::infinity());

	if (mMono)
		framerate = min(framerate, mMono->mVideoPostFilterGauge.GetVideoFrameRate());
	if (mLeft)
		framerate = min(framerate, mLeft->mVideoPostFilterGauge.GetVideoFrameRate());
	if (mRight)
		framerate = min(framerate, mRight->mVideoPostFilterGauge.GetVideoFrameRate());

	return framerate;
}

ArCameraSet::Frequency ArCameraSet::GetActualFramerate() const
{
	return double(mFramerateActualInHz)*si::hertz;
}

ArCameraSet::Duration ArCameraSet::GetLatency() const
{
	Duration latency =
		Duration::from_value(0);

	if (mMono)
		latency = max(latency, mMono->GetLatency());
	if (mLeft)
		latency = max(latency, mLeft->GetLatency());
	if (mRight)
		latency = max(latency, mRight->GetLatency());

	return latency;
}

void ArCameraSet::UpdateStereoRectify()
{
	if
	(
		mLeft and mRight and
		mLeft->mIsFrameSizeValid and
		mRight->mIsFrameSizeValid and
		(mLeft->mFrameSize == mRight->mFrameSize)
	)
	{
		const auto &leftInfo = mLeft->mInfo;
		auto leftM = leftInfo->GenerateCvCameraMatrix(mLeft->mFrameSize);
		auto leftDist = leftInfo->GenerateCvDistortionCoefficents(CameraProfile::CvDistortCoefSequence::K2P2K6S4Tau2);

		const auto &rightInfo = mRight->mInfo;
		auto rightM = rightInfo->GenerateCvCameraMatrix(mRight->mFrameSize);
		auto rightDist = rightInfo->GenerateCvDistortionCoefficents(CameraProfile::CvDistortCoefSequence::K2P2K6S4Tau2);

		cv::Matx33d leftR, rightR;
		cv::Matx34d leftP, rightP;
		cv::Matx44d q;
		const auto stereoTranslation = mInfo->GetCvStereoTranslation();

		// Apparently, "norm" in this context does not mean normalized.
		if (norm(stereoTranslation) != 0)
		{
			cv::stereoRectify
			(
				leftM, leftDist,
				rightM, rightDist,
				cv::Size2i(X(mLeft->mFrameSize), Y(mLeft->mFrameSize)),
				mInfo->GetCvStereoRotation(), stereoTranslation,
				leftR, rightR,
				leftP, rightP,
				q
			);
		}
		else
		{
			leftR = cv::Matx33d::eye();
			rightR = cv::Matx33d::eye();
		}

		mLeft->SetRectifyMatrix(leftR);
		mRight->SetRectifyMatrix(rightR);
	}
}

void ArCameraSet::SetCalibrationHandler(function<bool(ArCamera &camera, cv::UMat &in, cv::UMat &out)> &&handler)
{
	mCalibrationHandler = move(handler);
}

void ArCameraSet::GrabAndRetrieveFrame()
{
	bool frameGrabbed = true;

	if (mMono)
		frameGrabbed &= mMono->Grab();
	if (mLeft)
		frameGrabbed &= mLeft->Grab();
	if (mRight)
		frameGrabbed &= mRight->Grab();

	if (frameGrabbed)
	{
		while (mFrameReady)
			;

		//auto lock = unique_lock(mRetrievedFrameMutex);

		if (mMono)
			mMono->Retrieve();
		if (mLeft)
			mLeft->Retrieve();
		if (mRight)
			mRight->Retrieve();

		cv::ocl::finish();

		double framerateActualInHz = numeric_limits<double>::infinity();

		if (mMono)
			framerateActualInHz = min(framerateActualInHz, mMono->mFramerateActualInHz);
		if (mLeft)
			framerateActualInHz = min(framerateActualInHz, mLeft->mFramerateActualInHz);
		if (mRight)
			framerateActualInHz = min(framerateActualInHz, mRight->mFramerateActualInHz);

		mFramerateActualInHz = framerateActualInHz;

		mFrameReady = true;
		
		/*
		if (leftReady && rightReady)
		{
			auto &leftFrameGray = *mLeft->mFrameGray;
			auto &rightFrameGray = *mRight->mFrameGray;

			cv::cvtColor(*mLeft->mFrameBgrUndistorted, leftFrameGray, cv::COLOR_BGR2GRAY);
			cv::cvtColor(*mRight->mFrameBgrUndistorted, rightFrameGray, cv::COLOR_BGR2GRAY);

			auto stereoLeft = cv::StereoBM::create(512, 43);
			auto stereoRight = cv::StereoBM::create(512, 43);
			stereoRight->setMinDisparity(-512);

			stereoLeft->compute
			(
				leftFrameGray, rightFrameGray, *mLeft->mDisparityRaw
			);

			stereoRight->compute
			(
				rightFrameGray, leftFrameGray, *mRight->mDisparityRaw
			);

			mLeft->mDisparityRaw->convertTo(*mLeft->mDisparity, CV_32FC1, 1.0/8.0);
			mRight->mDisparityRaw->convertTo(*mRight->mDisparity, CV_32FC1, -1.0/8.0);
		}
		*/
	}
}

void ArCameraSet::HandleFrameRetrievalThread()
{
	const auto now = steady_clock::now();

	if (mMono)
		mMono->mLastFrameTargetOutputTimestamp = now;
	if (mLeft)
		mLeft->mLastFrameTargetOutputTimestamp = now;
	if (mRight)
		mRight->mLastFrameTargetOutputTimestamp = now;

	while (!mIsDestructing)
		GrabAndRetrieveFrame();
}

void ArCameraSet::Update()
{
	//GrabAndRetrieveFrame();

	bool stereoRectifyUpdateNeeded = false;

	if (mMono and mMono->mWasFrameSizeChanged)
		mMono->UpdateFrameSize();

	if (mLeft and mLeft->mWasFrameSizeChanged)
	{
		mLeft->UpdateFrameSize();
		stereoRectifyUpdateNeeded = true;
	}

	if (mRight and mRight->mWasFrameSizeChanged)
	{
		mRight->UpdateFrameSize();
		stereoRectifyUpdateNeeded = true;
	}

	if (stereoRectifyUpdateNeeded)
		UpdateStereoRectify();

	if (mFrameReady)
	{
		//auto lock = unique_lock(mRetrievedFrameMutex);

		if (mMono)
			mMono->Update();
		if (mLeft)
			mLeft->Update();
		if (mRight)
			mRight->Update();

		mFrameReady = false;
	}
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

void ArCameraSet::PrepareForRendering(optional<StereoChannel> channel)
{
	if (channel)
	{
		switch (*channel)
		{
			case StereoChannel::Center:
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
	else
	{
		PrepareCameraForRendering(mMono, false);
		PrepareCameraForRendering(mLeft, false);
		PrepareCameraForRendering(mRight, false);
	}
}

bool ArCameraSet::HandleCalibration(ArCamera &camera, cv::UMat &in, cv::UMat &out)
{
	if (mCalibrationHandler)
		return mCalibrationHandler(camera, in, out);
	else
		return false;
}
