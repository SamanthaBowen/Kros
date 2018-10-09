#include "ArCamera.hpp"

#include <opencv2/core.hpp>
#include <opencv2/core/ocl.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/videoio.hpp>

#include <OgreHardwarePixelBuffer.h>
#include <OgreMaterial.h>
#include <OgreMaterialManager.h>
#include <OgreTexture.h>
#include <OgreTextureManager.h>
#include <OgreTechnique.h>
#include <OgrePass.h>

#include <Unicorn/Aux/Graphics/Colors/Bgr.hpp>
#include <Unicorn/Xr/detail/Parts/Proxy.hpp>

using namespace std;
using namespace std::chrono;

using namespace Unicorn::Aux::Graphics::Colors;
using namespace Unicorn::Xr;
using namespace Unicorn::Xr::detail::Parts;

using namespace Unicorn::Sdk::Simulator::Viewers;

// Some Code from http://http://wiki.ogre3d.org/Creating+dynamic+textures, which is placed in the Public Domain.
// https://wiki.ogre3d.org/Public+Domain+Unlicense

ArCamera::ArCamera() :
	mVideo(make_unique<cv::VideoCapture>(0)),
	mFrameYuyv(make_unique<cv::UMat>(cv::USAGE_ALLOCATE_DEVICE_MEMORY)),
	mFrameBgr(make_unique<cv::UMat>(cv::USAGE_ALLOCATE_DEVICE_MEMORY)),
	mFrameSize
	(
		{
			size_t(mVideo->get(cv::CAP_PROP_FRAME_WIDTH)),
			size_t(mVideo->get(cv::CAP_PROP_FRAME_HEIGHT))
		}
	),
	mTexturePool
	(
		Ogre::TEX_TYPE_2D,
		X(mFrameSize), Y(mFrameSize),
		0,
		Ogre::PF_BYTE_BGR
	),
	mTextureState(nullptr),
	mProxy(AddChild(yield_shared(new Proxy())))
{
	mVideo->set(cv::CAP_PROP_CONVERT_RGB, false);
}

void ArCamera::HandleThemeChanged()
{
	mProxy->SetMesh(GetTheme()->GetPlaneCanvasMesh());
}

void ArCamera::Grab()
{
	mVideo->grab();
}

namespace
{
	template <typename T>
	bool IsReady(const future<T> &future)
	{
		return future.wait_for(seconds(0)) != future_status::timeout;
	}
}

void ArCamera::Retrieve()
{
	if (mVideo->retrieve(*mFrameYuyv))
	{
		cv::cvtColor(*mFrameYuyv, *mFrameBgr, cv::COLOR_YUV2BGR_YUYV);
		//mFrameYuyv->copyTo(*mFrameBgr);

		// TODO: It would be flippin' cool if we could just copy from GPU memory directly to GPU memory.

		const auto texture = mTexturePool.Allocate();
		texture->getBuffer()->lock(Ogre::HardwareBuffer::HBL_DISCARD);

		mTextureFutures.push
		(
			async
			(
				&ArCamera::FillTexture,
				this,
				mFrameBgr->getMat(cv::ACCESS_READ).clone(),
				texture
			)
		);
	}

	while (!mTextureFutures.empty() && IsReady(mTextureFutures.front()))
	{
		auto oldTexture = exchange(mTextureCurrent, mTextureFutures.front().get());
		mTextureFutures.pop();

		mTextureCurrent->getBuffer()->unlock();

		if (oldTexture)
			mTexturePool.Free(move(oldTexture));
	}

	if (mTextureCurrent)
	{
		if (!mMaterial)
		{
			mMaterial =
				Ogre::MaterialManager::getSingleton().create
				(
					"Unicorn_Sdk_Simulator_" + std::to_string(uint64_t(&mMaterial)),
					Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME
				);

			Ogre::Technique *t0 = mMaterial->getTechnique(0);
			Ogre::Pass *p0 = t0->getPass(0);

			mTextureState = p0->createTextureUnitState();
			mTextureState->setTextureFiltering(Ogre::TextureFilterOptions::TFO_NONE);

			p0->setVertexProgram("Ar_v");
			p0->setFragmentProgram("Ar_f");

			mProxy->SetMaterial(mMaterial);
		}

		mTextureState->setTexture(mTextureCurrent);
	}
}

shared_ptr<Ogre::Texture> ArCamera::FillTexture
(
	cv::Mat frameBgr,
	shared_ptr<Ogre::Texture> texture
)
{
	const Ogre::PixelBox &pixelBox = texture->getBuffer()->getCurrentLock();

	if (!frameBgr.isContinuous() || !pixelBox.isConsecutive())
		throw logic_error("Input or output pixel data not consecutive.");

	const auto frameBegin = reinterpret_cast<const Bgr<uint8_t> *>(frameBgr.ptr<uint8_t>(0));
	const auto frameEnd = frameBegin + (X(mFrameSize) * Y(mFrameSize));
	const auto texBegin = reinterpret_cast<Bgr<uint8_t>*>(pixelBox.data);

	copy(frameBegin, frameEnd, texBegin);

	return texture;
}
