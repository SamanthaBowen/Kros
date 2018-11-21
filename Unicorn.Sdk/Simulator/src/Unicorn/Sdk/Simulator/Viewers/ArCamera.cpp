#include "ArCamera.hpp"

#include <cmath>

#include <opencv2/core.hpp>
#include <opencv2/core/ocl.hpp>
#include <opencv2/core/opengl.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/videoio.hpp>
#include <opencv2/calib3d.hpp>

#include <OgreHardwarePixelBuffer.h>
#include <OgreMaterial.h>
#include <OgreMaterialManager.h>
#include <OgreSceneNode.h>
#include <OgreTexture.h>
#include <OgreTextureManager.h>
#include <OgreTechnique.h>
#include <OgrePass.h>
#include <OgreGL3PlusTexture.h>

#include <Unicorn/Aux/Graphics/Colors/Bgr.hpp>
#include <Unicorn/Xr/detail/Parts/Proxy.hpp>

#include "Unicorn/Sdk/Simulator/detail/ArOverlay.hpp"
#include "Unicorn/Sdk/Simulator/detail/CameraProfile.hpp"

using namespace std;
using namespace std::chrono;
using namespace std::filesystem;

using namespace boost::qvm;
using namespace boost::units;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Aux::Graphics::Colors;
using namespace Unicorn::Xr;
using namespace Unicorn::Xr::detail::Parts;

using namespace Unicorn::Sdk::Simulator::detail;
using namespace Unicorn::Sdk::Simulator::Viewers;

// Some Code from https://wiki.ogre3d.org/Creating+dynamic+textures, which is placed in the Public Domain.
// https://wiki.ogre3d.org/Public+Domain+Unlicense

namespace
{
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
}

ArCamera::ArCamera() :
	ArCamera("/dev/video0", make_unique<CameraProfile>())
{
}

ArCamera::ArCamera(const utf8 &cameraPath, const path &profilePath, Orientation orientation) :
	ArCamera(cameraPath, make_unique<CameraProfile>(cv::FileStorage(profilePath.string(), cv::FileStorage::READ)), orientation)
{
}

ArCamera::ArCamera(const utf8 &cameraPath, unique_ptr<CameraProfile> &&profile, Orientation orientation) :
	mProfile(move(profile)),
	mVideo(make_unique<cv::VideoCapture>(cameraPath, cv::CAP_V4L2)),
	mOrientation(orientation),
	mFrameRaw(make_unique<cv::UMat>(cv::USAGE_ALLOCATE_DEVICE_MEMORY)),
	mFrameBgrDistorted(make_unique<cv::UMat>(cv::USAGE_ALLOCATE_DEVICE_MEMORY)),
	mFrameBgrUndistorted(make_unique<cv::UMat>(cv::USAGE_ALLOCATE_DEVICE_MEMORY)),
	mFrameMarked(make_unique<cv::UMat>(cv::USAGE_ALLOCATE_DEVICE_MEMORY)),
	mMaterialPass0(nullptr),
	mTextureColorState(nullptr),
	mTextureDepthState(nullptr),
	mOverlay(nullptr)
{
	// TODO: Automatically get best mode.
	//SetVideoMode(*mVideo, uint32_t(ColorEncoding::UYVY), 1920, 1080, 60);
	//SetVideoMode(*mVideo, uint32_t(ColorEncoding::MJPG), 1920, 1080, 60);
	SetVideoMode(*mVideo, uint32_t(ColorEncoding::UYVY), 1280, 720, 60);
	//SetVideoMode(*mVideo, uint32_t(ColorEncoding::MJPG), 1280, 720, 30);
	//SetVideoMode(*mVideo, uint32_t(ColorEncoding::YUYV), 612, 460, 30);

	mColorEncoding = ColorEncoding(mVideo->get(cv::CAP_PROP_FOURCC));

	switch (mColorEncoding)
	{
		case ColorEncoding::UYVY:
		case ColorEncoding::YUYV:
			mVideo->set(cv::CAP_PROP_CONVERT_RGB, false);
			break;
		case ColorEncoding::MJPG:
			break;
	}

	mFrameRawSize =
		{
			size_t(mVideo->get(cv::CAP_PROP_FRAME_WIDTH)),
			size_t(mVideo->get(cv::CAP_PROP_FRAME_HEIGHT))
		};

	if ((uint8_t(mOrientation) % 2) == 0)
		mFrameSize = mFrameRawSize;
	else
	{
		mFrameSize =
			{
				Y(mFrameRawSize),
				X(mFrameRawSize)
			};
	}

	mTexture =
		Ogre::TextureManager::getSingleton().createManual
		(
			"Unicorn_Sdk_Simulator_" + std::to_string(uint64_t(&mTexture)),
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

	if (const auto textureOgl = dynamic_pointer_cast<Ogre::GL3PlusTexture>(mTexture))
	{
		mTextureCv =
			make_unique<cv::ogl::Texture2D>
			(
				cv::Size(X(mFrameSize), Y(mFrameSize)),
				cv::ogl::Texture2D::Format::RGB,
				textureOgl->getGLID(),
				false
			);

		mBufferCv =
			make_unique<cv::ogl::Buffer>
			(
				cv::Size(X(mFrameSize), Y(mFrameSize)),
				CV_8UC3,
				cv::ogl::Buffer::Target::PIXEL_UNPACK_BUFFER,
				true
			);

		mBufferCvMapped = make_unique<cv::UMat>();
		*mBufferCvMapped = cv::ogl::mapGLBuffer(*mBufferCv, cv::AccessFlag::ACCESS_WRITE);
	}
	else
		throw runtime_error("Unicorn Simulator must be started using OpenGL 3+.");

	const float maxDepth = nextafter(1.0f, 0.0f);

	const auto textureDepthBuffer = mTextureDepth->getBuffer();
	textureDepthBuffer->lock(Ogre::HardwareBuffer::HBL_DISCARD);
	const auto &pixelBox = textureDepthBuffer->getCurrentLock();

	if (!pixelBox.isConsecutive())
		throw logic_error("Internal Unicorn Error: Non-consecutive pixel box not supported.");

	float *const pixelsBegin = reinterpret_cast<float*>(pixelBox.data);
	float *const pixelsEnd = pixelsBegin + X(mFrameSize) * Y(mFrameSize);
	for (float *pixel = pixelsBegin; pixel != pixelsEnd; ++pixel)
		*pixel = maxDepth;

	textureDepthBuffer->unlock();

	UpdateUndistortMaps();
}

ArCamera::~ArCamera()
{
	if (mBufferCvMapped)
		cv::ogl::unmapGLBuffer(*mBufferCvMapped);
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

	const auto &fov = mProfile->GetFov();
	Ogre::Vector2 tanHalfFov;

	if ((uint8_t(mOrientation) % 2) == 0)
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

	mTextureColorState = mMaterialPass0->createTextureUnitState();
	mTextureColorState->setTextureFiltering(Ogre::TextureFilterOptions::TFO_NONE);

	// TODO: Set filtering to something smooth?
	mTextureDepthState = mMaterialPass0->createTextureUnitState();
	mTextureDepthState->setTextureFiltering(Ogre::TextureFilterOptions::TFO_NONE);

	mOverlay->SetMaterial(mMaterial);

	mTextureColorState->setTexture(mTexture);
	mTextureDepthState->setTexture(mTextureDepth);
}

void ArCamera::UpdateUndistortMaps()
{
	auto cameraMatrix = mProfile->GenerateCvCameraMatrix(mFrameRawSize);
	auto distortCoefs = mProfile->GenerateCvDistortionCoefficents(CameraProfile::CvDistortCoefSequence::K2P2K6S4Tau2);

	cv::Mat newCameraMatrix;
	newCameraMatrix =
		cv::getOptimalNewCameraMatrix
		(
			cameraMatrix, distortCoefs,
			cv::Size(X(mFrameRawSize), Y(mFrameRawSize)),
			0,
			cv::Size(X(mFrameRawSize), Y(mFrameRawSize))
		);

	// TODO: cv::Matx (e.g. Matx33d) is amazing and we should use it more often.

	try
	{
		cv::initUndistortRectifyMap
		(
			cameraMatrix, distortCoefs,
			cv::noArray(),
			newCameraMatrix,
			cv::Size(X(mFrameRawSize), Y(mFrameRawSize)),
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
	return mVideo->grab();
}

bool ArCamera::GrabAndRetrieve()
{
	if (Grab() && mVideo->retrieve(*mFrameRaw))
	{
		switch (mColorEncoding)
		{
			case ColorEncoding::UYVY:
				cv::cvtColor(*mFrameRaw, *mFrameBgrDistorted, cv::COLOR_YUV2BGR_UYVY);
				break;
			case ColorEncoding::YUYV:
				cv::cvtColor(*mFrameRaw, *mFrameBgrDistorted, cv::COLOR_YUV2BGR_YUYV);
				break;
			case ColorEncoding::MJPG:
				//cv::cvtColor(*mFrameRaw, *mFrameBgrDistorted, cv::COLOR_BGR2BGR);
				mFrameRaw->copyTo(*mFrameBgrDistorted);
				break;
			default:
				throw logic_error("The given color encoding is not yet supported.");
				break;
		}

		cv::remap
		(
			*mFrameBgrDistorted, *mFrameBgrUndistorted,
			mUndistortMap1, mUndistortMap2,
			cv::INTER_LINEAR
		);

		cv::flip(*mFrameBgrUndistorted, *mFrameBgrUndistorted, 0);

		switch (mOrientation)
		{
			case Orientation::Identity:
				break;
			case Orientation::_90DegreesCc:
				cv::rotate(*mFrameBgrUndistorted, *mFrameBgrUndistorted, cv::ROTATE_90_COUNTERCLOCKWISE);
				break;
			case Orientation::_180DegreesCc:
				cv::rotate(*mFrameBgrUndistorted, *mFrameBgrUndistorted, cv::ROTATE_180);
				break;
			case Orientation::_270DegreesCc:
				cv::rotate(*mFrameBgrUndistorted, *mFrameBgrUndistorted, cv::ROTATE_90_CLOCKWISE);
				break;
		}

		cv::ocl::finish();

		return true;
	}
	else
		return false;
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
	//if (mGrabFuture.valid() && IsReady(mGrabFuture))
	if (GrabAndRetrieve())
	{
		//if (mGrabFuture.get())// && mVideo->retrieve(*mFrameRaw))
		{
			mFrameBgrUndistorted->copyTo(*mFrameMarked);

			/*
			const cv::Size chessboardPatternSize(6, 7);
			vector<cv::Point2f> chessboardCorners;

			if
			(
				cv::findChessboardCorners
				(
					*mFrameBgrUndistorted,
					chessboardPatternSize,
					chessboardCorners,
					cv::CALIB_CB_ADAPTIVE_THRESH |
					cv::CALIB_CB_NORMALIZE_IMAGE |
					cv::CALIB_CB_FAST_CHECK
				)
			)
			{
				cv::Mat frameGray;
				cv::cvtColor(*mFrameBgrUndistorted, frameGray, cv::COLOR_BGR2GRAY);

				cv::cornerSubPix
				(
					frameGray,
					chessboardCorners,
					cv::Size(11, 11),
					cv::Size(-1, -1),
					cv::TermCriteria(cv::TermCriteria::EPS + cv::TermCriteria::COUNT, 32, 0.001)
				);

				cv::drawChessboardCorners
				(
					*mFrameMarked,
					chessboardPatternSize,
					chessboardCorners,
					true
				);
			}
			*/

			mFrameMarked->copyTo(*mBufferCvMapped);
			mTextureCv->copyFrom(*mBufferCv);

			if (!mOverlay)
				SetupOverlay();
		}
	}

	//if (!mGrabFuture.valid())
	//	mGrabFuture = async(&ArCamera::GrabAndRetrieve, this);
}

void ArCamera::PrepareForRendering(bool overlayVisible)
{
	if (mOverlay)
		mOverlay->setVisible(overlayVisible);
}
