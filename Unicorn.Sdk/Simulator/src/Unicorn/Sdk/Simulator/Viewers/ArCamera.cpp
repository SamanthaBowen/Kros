#include "ArCamera.hpp"

#include <cmath>

#include <opencv2/core.hpp>
#include <opencv2/core/opengl.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/calib3d.hpp>

#include <OgreHardwarePixelBuffer.h>
#include <OgreMaterial.h>
#include <OgreMaterialManager.h>
#include <OgreSceneNode.h>
#include <OgreTextureManager.h>
#include <OgreTechnique.h>
#include <OgrePass.h>

#include <Unicorn/Aux/Graphics/Colors/Bgr.hpp>

#include <Unicorn/Aux/Media/Control/EndOfStream.hpp>
#include <Unicorn/Aux/Media/Video/Frame.hpp>
#include <Unicorn/Aux/Media/Video/IntraframeFormat.hpp>

#include <Unicorn/Xr/detail/Parts/Proxy.hpp>

#include "Unicorn/Sdk/Simulator/CameraInfo.hpp"
#include "Unicorn/Sdk/Simulator/detail/ArOverlay.hpp"
#include "Unicorn/Sdk/Simulator/detail/InteropTexture.hpp"

#include "ArCameraSet.hpp"

using namespace std;
using namespace std::chrono;
using namespace std::filesystem;

using namespace boost::qvm;
using namespace boost::units;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Aux::Graphics::Colors;

using namespace Unicorn::Aux::Media;
using namespace Unicorn::Aux::Media::Control;
using namespace Unicorn::Aux::Media::Video;
using namespace Unicorn::Aux::Media::Sources;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::detail::Parts;

using namespace Unicorn::Sdk::Simulator::detail;
using namespace Unicorn::Sdk::Simulator::Viewers;

// Some Code from https://wiki.ogre3d.org/Creating+dynamic+textures, which is placed in the Public Domain.
// https://wiki.ogre3d.org/Public+Domain+Unlicense

namespace
{
	/*
	void SetVideoMode(cv::VideoCapture &video, uint32_t colorEncoding, uint32_t width, uint32_t height, double fps)
	{
		video.set(cv::CAP_PROP_FRAME_WIDTH, width);
		video.set(cv::CAP_PROP_FRAME_HEIGHT, height);
		video.set(cv::CAP_PROP_FPS, fps);
		video.set(cv::CAP_PROP_FOURCC, colorEncoding);

		const auto actualWidth = video.get(cv::CAP_PROP_FRAME_WIDTH);
		const auto actualHeight = video.get(cv::CAP_PROP_FRAME_HEIGHT);
		//const auto actualFps = video.get(cv::CAP_PROP_FPS);
		const auto actualColorEncoding = video.get(cv::CAP_PROP_FOURCC);

		if
		(
			(actualWidth != width) or
			(actualHeight != height) or
			//(actualFps != fps) // Don't check FPS, since it might vary.
			(actualColorEncoding != colorEncoding)
		)
		{
			throw
				runtime_error
				(
					std::to_string(width) + "x" + std::to_string(height) + " @" + std::to_string(fps) +
					" with the specified color encoding" + " is not available.");
		}
	}
	*/

	bool TrySetFormats(V4lSource &source)
	{
		return false;
	}

	template <typename T0, typename... TR>
	bool TrySetFormats(V4lSource &source, const T0& format0, const TR&... formatsR)
	{
		if (source.TrySetFormat(format0))
			return true;
		else
			return TrySetFormats(source, formatsR...);
	}

	IntraframeFormat VideoMjpegFormat(uint32_t width, uint32_t height)
	{
		return
			IntraframeFormat
			(
				FrameFormat::GetMjpegFormat({ width, height }, IccProfile::GetSrgbProfile())
			);
	}

	IntraframeFormat VideoMjpegFormat(uint32_t width, uint32_t height, int32_t fps)
	{
		return
			IntraframeFormat
			(
				FrameFormat::GetMjpegFormat({ width, height }, IccProfile::GetSrgbProfile()),
				IntraframeFormat::Frequency::from_value(fps)
			);
	}
}

ArCamera::ArCamera(ArCameraSet *cameraSet, const CameraInfo &info) :
	ArCamera(cameraSet, info.mDevicePath, info)
{
}

ArCamera::ArCamera(ArCameraSet *cameraSet, const utf8 &cameraPath, const CameraInfo &info) :
	mCameraSet(cameraSet),
	mInfo(make_unique<CameraInfo>(info)),
	//mVideo(make_unique<cv::VideoCapture>(cameraPath, cv::CAP_V4L2)),
	mVideoSource(path(string(cameraPath))),
	mMaterialPass0(nullptr),
	mTextureColorState(nullptr),
	mTextureDepthState(nullptr),
	mOverlay(nullptr),
	mRectifyMatrix(cv::Matx33d::eye()),
	mUndistortMap1(cv::USAGE_ALLOCATE_DEVICE_MEMORY),
	mUndistortMap2(cv::USAGE_ALLOCATE_DEVICE_MEMORY),
	mFramerateActualInHz(0)
{
	//SetVideoMode(*mVideo, uint32_t(ColorEncoding::MJPG), 1920, 1080, 60);
	//SetVideoMode(*mVideo, uint32_t(ColorEncoding::UYVY), 1280, 720, 60);
	//SetVideoMode(*mVideo, uint32_t(ColorEncoding::MJPG), 1280, 720, 60);
	//SetVideoMode(*mVideo, uint32_t(ColorEncoding::MJPG), 1280, 720, 30);
	//SetVideoMode(*mVideo, uint32_t(ColorEncoding::YUYV), 612, 460, 30);

	if
	(
		!TrySetFormats
		(
			mVideoSource,
			VideoMjpegFormat(1920, 1080, 60),
			VideoMjpegFormat(1280, 720, 60),
			//VideoMjpegFormat(1920, 1080, 30),
			VideoMjpegFormat(1280, 720, 30)
			//VideoMjpegFormat(1920, 1080),
			//VideoMjpegFormat(1280, 720),
			//VideoMjpegFormat(612, 460)
		)
	)
		throw runtime_error("Could not use any supported video format.");

	auto autoExposureControl = mVideoSource.GetAutoExposureControl();
	auto exposureControl = mVideoSource.GetExposureControl();
	auto gainControl = mVideoSource.GetGainControl();

	if (autoExposureControl and exposureControl and gainControl)
	{
		autoExposureControl->SetValue(false);
		exposureControl->SetValue((1/60.0) * si::seconds);
		gainControl->SetValue(1);
	}

	//mColorEncoding = ColorEncoding(mVideo->get(cv::CAP_PROP_FOURCC));
	mColorEncoding = ImageEncoding::B8G8R8;

	switch (mColorEncoding)
	{
		case ImageEncoding::UYVY:
		case ImageEncoding::YUYV:
			//mVideo->set(cv::CAP_PROP_CONVERT_RGB, false);
			//mFrameBgrDistorted = make_unique<cv::UMat>(cv::USAGE_ALLOCATE_DEVICE_MEMORY);
			break;
		case ImageEncoding::Mjpeg:
		case ImageEncoding::Jpeg:
		case ImageEncoding::B8G8R8:
			//mFrameBgrDistorted = mFrameRaw;
			break;
	}

	/*
	mFrameRawSize =
		{
			size_t(mVideo->get(cv::CAP_PROP_FRAME_WIDTH)),
			size_t(mVideo->get(cv::CAP_PROP_FRAME_HEIGHT))
		};
	*/

	// TODO: RasterVideoFormat so we don't have to keep casting.
	mFrameRawSize = dynamic_cast<const IntraframeFormat &>(mVideoSource.GetFormat().get()).GetFrameFormat().GetImageFormat().GetResolution();

	if ((uint8_t(mInfo->GetOrientation()) % 2) == 0)
		mFrameSize = mFrameRawSize;
	else
	{
		mFrameSize =
			{
				Y(mFrameRawSize),
				X(mFrameRawSize)
			};
	}

	//mFrameRaw(make_shared<cv::UMat>(cv::USAGE_ALLOCATE_DEVICE_MEMORY)),
	//mFrameBgrDistorted(make_unique<cv::UMat>(cv::USAGE_ALLOCATE_DEVICE_MEMORY)),
	//mFrameBgrUndistorted(make_unique<cv::UMat>(cv::USAGE_ALLOCATE_DEVICE_MEMORY)),
	//mFrameGray(make_unique<cv::UMat>(cv::USAGE_ALLOCATE_DEVICE_MEMORY)),
	//mFrameMarked(make_unique<cv::UMat>(cv::USAGE_ALLOCATE_DEVICE_MEMORY)),
	//mDisparityRaw(make_unique<cv::UMat>(cv::USAGE_ALLOCATE_DEVICE_MEMORY)),
	//mDisparity(make_unique<cv::UMat>(cv::USAGE_ALLOCATE_DEVICE_MEMORY)),

	// Note that Opencv puts rows before cols in the constructor.
	mFrameBgrDistorted = make_unique<cv::UMat>(Y(mFrameRawSize), X(mFrameRawSize), CV_8UC3, cv::USAGE_ALLOCATE_DEVICE_MEMORY);
	mFrameBgrUndistorted = make_unique<cv::UMat>(Y(mFrameSize), X(mFrameSize), CV_8UC3, cv::USAGE_ALLOCATE_DEVICE_MEMORY);
	mFrameGray = make_unique<cv::UMat>(Y(mFrameSize), X(mFrameSize), CV_8UC3, cv::USAGE_ALLOCATE_DEVICE_MEMORY);
	mFrameMarked = make_unique<cv::UMat>(Y(mFrameSize), X(mFrameSize), CV_8UC3, cv::USAGE_ALLOCATE_DEVICE_MEMORY);

	mTextureColor =
		Ogre::TextureManager::getSingleton().createManual
		(
			"Unicorn_Sdk_Simulator_" + std::to_string(uint64_t(&mTextureColor)),
			Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME,
			Ogre::TEX_TYPE_2D,
			X(mFrameSize), Y(mFrameSize),
			0,
			Ogre::PF_BYTE_BGR,
			Ogre::TextureUsage::TU_DYNAMIC_WRITE_ONLY_DISCARDABLE
		);

	mTextureDepth =
		Ogre::TextureManager::getSingleton().createManual
		(
			"Unicorn_Sdk_Simulator_" + std::to_string(uint64_t(&mTextureDepth)),
			Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME,
			Ogre::TEX_TYPE_2D,
			X(mFrameSize), Y(mFrameSize),
			0,
			Ogre::PF_FLOAT32_R,
			Ogre::TextureUsage::TU_DYNAMIC_WRITE_ONLY_DISCARDABLE
		);

	mTextureColor.GetOpencvUMat() = cv::Vec3i(255, 255, 255);
	mTextureDepth.GetOpencvUMat() = cv::Scalar(0);

	UpdateUndistortRectifyMap();
}

ArCamera::Duration ArCamera::GetLatency() const
{
	return mVideoPostFilterGauge.GetVideoLatency() - mVideoPreFilterGauge.GetVideoLatency();
}

void ArCamera::SetupOverlay()
{
	mOverlay = new ArOverlay();

	{
		auto sceneNode = GetSceneNode();
		sceneNode->attachObject(mOverlay);
	}

	mMaterial =
		Ogre::MaterialManager::getSingleton().create
		(
			"Unicorn_Sdk_Simulator_" + std::to_string(uint64_t(&mMaterial)),
			Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME
		);

	Ogre::Technique *t0 = mMaterial->getTechnique(0);
	mMaterialPass0 = t0->getPass(0);

	// Set programs and FOV argument.
	mMaterialPass0->setVertexProgram("Ar_v");
	mMaterialPass0->setFragmentProgram("Ar_f");

	mTextureColorState = mMaterialPass0->createTextureUnitState();
	mTextureColorState->setTextureFiltering(Ogre::TextureFilterOptions::TFO_NONE);

	// TODO: Set filtering to something smooth?
	mTextureDepthState = mMaterialPass0->createTextureUnitState();
	mTextureDepthState->setTextureFiltering(Ogre::TextureFilterOptions::TFO_NONE);

	mOverlay->SetMaterial(mMaterial);

	mTextureColorState->setTexture(mTextureColor.GetOgreTexture());
	mTextureDepthState->setTexture(mTextureDepth.GetOgreTexture());

	UpdateOverlay();
}

void ArCamera::UpdateOverlay()
{
	const auto &fov = mInfo->GetProfile().GetFov();
	Ogre::Vector2 tanHalfFov;

	if ((uint8_t(mInfo->GetOrientation()) % 2) == 0)
	{
		tanHalfFov =
			Ogre::Vector2
			(
				tan(double(X(fov) / si::radians)/2),
				tan(double(Y(fov) / si::radians)/2)
			);
	}
	else
	{
		tanHalfFov =
			Ogre::Vector2
			(
				tan(double(Y(fov) / si::radians)/2),
				tan(double(X(fov) / si::radians)/2)
			);
	}

	mMaterialPass0->getVertexProgramParameters()->setNamedConstant("tanHalfFov", tanHalfFov);
}

void ArCamera::UpdateUndistortRectifyMap()
{
	auto cameraMatrix = mInfo->GenerateCvCameraMatrix(mFrameSize);
	auto distortCoefs = mInfo->GenerateCvDistortionCoefficents(CameraProfile::CvDistortCoefSequence::K2P2K6S4Tau2);

	cv::Mat newCameraMatrix;
	newCameraMatrix =
		cv::getOptimalNewCameraMatrix
		(
			cameraMatrix, distortCoefs,
			cv::Size(X(mFrameSize), Y(mFrameSize)),
			0,
			cv::Size(X(mFrameSize), Y(mFrameSize))
		);

	// TODO: cv::Matx (e.g. Matx33d) is amazing and we should use it more often.

	// TODO: Any orientation except for Identity, will lead to slighly incorrect results. Fix this.

	try
	{
		cv::initUndistortRectifyMap
		(
			cameraMatrix, distortCoefs,
			mRectifyMatrix,
			newCameraMatrix,
			cv::Size(X(mFrameSize), Y(mFrameSize)),
			CV_32FC2,
			mUndistortMap1,
			mUndistortMap2
		);
	}
	catch (const exception &ex)
	{
		terminate();
	}
}

bool ArCamera::Grab()
{
	//return mVideo->grab();

	if (!mVideoInput)
		return false;

	while (true)
	{
		auto message = mVideoInput->Read();

		if (auto frame = dynamic_cast<Frame *>(&*message))
		{
			const auto &plane = frame->GetImage().GetPlane(0);

			if (frame->GetFormat().get().GetImageFormat().GetResolution() != mFrameRawSize)
				throw runtime_error("Frame resolution does not match expectation.");

			cv::Mat mat(Y(mFrameRawSize), X(mFrameRawSize), CV_8UC3, (uint8_t *)(plane.Buffer.data()), cv::Mat::AUTO_STEP);
			mat.copyTo(*mFrameBgrDistorted);

			const auto targetOutputTimestamp = frame->GetTargetOutputTimestamp();
			const auto frameInterval = targetOutputTimestamp - exchange(mLastFrameTargetOutputTimestamp, targetOutputTimestamp);

			mFramerateActualInHz = 1.0/duration_cast<duration<double>>(frameInterval).count();

			return true;
		}
		else if (const auto eos = dynamic_cast<const EndOfStream *>(&*message))
		{
			mVideoInput = nullptr;
			return false;
		}
	}

	return false;
}

bool ArCamera::Retrieve()
{
	/*
	if (mVideo->retrieve(*mFrameBgrDistorted))
	{
	*/
		switch (mColorEncoding)
		{
			case ImageEncoding::UYVY:
				cv::cvtColor(*mFrameBgrDistorted, *mFrameBgrDistorted, cv::COLOR_YUV2BGR_UYVY);
				break;
			case ImageEncoding::YUYV:
				cv::cvtColor(*mFrameBgrDistorted, *mFrameBgrDistorted, cv::COLOR_YUV2BGR_YUYV);
				break;
			case ImageEncoding::B8G8R8:
			case ImageEncoding::Mjpeg:
			case ImageEncoding::Jpeg:
				//if (mFrameRaw != mFrameBgrDistorted)
				//	mFrameRaw->copyTo(*mFrameBgrDistorted);
				break;
			default:
				throw logic_error("The given color encoding is not yet supported.");
				break;
		}

		switch (mInfo->GetOrientation())
		{
			case Orientation::Identity:
				break;
			case Orientation::_90DegreesCc:
				cv::rotate(*mFrameBgrDistorted, *mFrameBgrDistorted, cv::ROTATE_90_COUNTERCLOCKWISE);
				break;
			case Orientation::_180DegreesCc:
				cv::rotate(*mFrameBgrDistorted, *mFrameBgrDistorted, cv::ROTATE_180);
				break;
			case Orientation::_270DegreesCc:
				cv::rotate(*mFrameBgrDistorted, *mFrameBgrDistorted, cv::ROTATE_90_CLOCKWISE);
				break;
		}

		cv::remap
		(
			*mFrameBgrDistorted, *mFrameBgrUndistorted,
			mUndistortMap1, mUndistortMap2,
			cv::INTER_LINEAR
		);

		cv::flip(*mFrameBgrUndistorted, *mFrameBgrUndistorted, 0);

		return true;
	/*
	}
	else
		return false;
	*/
}

namespace
{
	template <typename T>
	bool IsReady(const future<T> &future)
	{
		return future.wait_for(seconds(0)) != future_status::timeout;
	}
}

void ArCamera::Update()
{
	auto &colorOcvMat = mTextureColor.GetOpencvUMat();

	if (mCameraSet->HandleCalibration(*this, *mFrameBgrUndistorted, *mFrameMarked))
		mFrameMarked->copyTo(colorOcvMat);
	else
		mFrameBgrUndistorted->copyTo(colorOcvMat);

	//auto &depthOcvMat = mTextureDepth.GetOpencvUMat();
	//mDisparity->copyTo(depthOcvMat);

	mTextureColor.CopyOpencvToOgre();
	mTextureDepth.CopyOpencvToOgre();

	if (!mOverlay)
		SetupOverlay();
}

void ArCamera::PrepareForRendering(bool overlayVisible)
{
	if (mOverlay)
		mOverlay->setVisible(overlayVisible);
}

void ArCamera::SetProfile(CameraProfile &&profile)
{
	mInfo->SetProfile(move(profile));
	UpdateUndistortRectifyMap();
	UpdateOverlay();
}

void ArCamera::SetRectifyMatrix(const cv::Matx33d &rectifyMatrix)
{
	mRectifyMatrix = rectifyMatrix;
	UpdateUndistortRectifyMap();
}
