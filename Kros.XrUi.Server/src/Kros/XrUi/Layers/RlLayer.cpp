#define BOOST_BIND_NO_PLACEHOLDERS

#include "RlLayer.hpp"

#include <functional>
#include <Kros/Utils/Memory/object_pool.hpp>
#include <Kros/Aux/Media/Filters/Queue.hpp>
#include <Kros/Aux/Media/Video/IntraframeFormat.hpp>
#include <Kros/Aux/Media/Video/Codecs/OpencvCodec.hpp>
#include <OgreTextureManager.h>
#include <OgreGL3PlusTexture.h>

using namespace std;
using namespace std::chrono;
using namespace std::placeholders;
using namespace boost::qvm;
using namespace boost::units;
using namespace Kros::Utils;

using namespace Kros::Aux;
using namespace Kros::Aux::Media;
using namespace Kros::Aux::Media::Control;
using namespace Kros::Aux::Media::Video;
using namespace Kros::Aux::Media::Video::Optics;

using namespace Kros::XrUi;
using namespace Kros::XrUi::detail;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Layers;
using namespace Kros::XrUi::Scenes;

#include "../detail/OgreMediaConvert.hpp"

namespace
{
	struct ViewImageInfo
	{
		public:
			ViewImageInfo(vec<size_t, 2> resolution, PixelImageEncoding imageEncoding);

			const shared_ptr<Ogre::GL3PlusTexture> &GetTexture();
		private:
			static constexpr auto depth = 1;
			static constexpr auto mipmapCount = 0;

			vec<size_t, 2> mResolution;
			PixelImageEncoding mImageEncoding;
			shared_ptr<Ogre::GL3PlusTexture> mTexture;
	};

	ViewImageInfo::ViewImageInfo(vec<size_t, 2> resolution, PixelImageEncoding imageEncoding) :
		mResolution(resolution),
		mImageEncoding(imageEncoding)
	{
	}

	const shared_ptr<Ogre::GL3PlusTexture> &ViewImageInfo::GetTexture()
	{
		// HACK: The only reason this texture is lazily constructed is to avoid multithreading issues with OpenGL.

		if (!mTexture)
		{
			mTexture =
				checked_dynamic_pointer_cast<Ogre::GL3PlusTexture>
					(
						Ogre::TextureManager::getSingleton()
							.createManual
							(
								"Texture_" + to_string(uintptr_t(this)),
								Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME,
								Ogre::TEX_TYPE_2D,
								X(mResolution), Y(mResolution), depth, mipmapCount,
								ToOgre(mImageEncoding),
								Ogre::TextureUsage::TU_DYNAMIC_WRITE_ONLY_DISCARDABLE
							)
					);
		}

		return mTexture;
	}
}

class RlLayer::ViewInfo
{
	public:
		ViewInfo(vec<size_t, 2> resolution, PixelImageEncoding imageEncoding, Length approximateDepth);

		void Update(const Subimage &subimage);
		LayerViewImage Render(const Space &viewerSpace, const Space &rlLayerSpace, const OpticalView &opticalView);
	private:
		Length mApproximateDepth;

		object_pool<ViewImageInfo, 2> mTextureUnrendered;
		shared_ptr<Ogre::GL3PlusTexture> mTextureRendered;
};

RlLayer::ViewInfo::ViewInfo(vec<size_t, 2> resolution, PixelImageEncoding imageEncoding, Length approximateDepth) :
	mApproximateDepth(approximateDepth),
	mTextureUnrendered
	(
		[resolution, imageEncoding] ()
		{
			return new ViewImageInfo(resolution, imageEncoding);
		}
	)
{
}

void RlLayer::ViewInfo::Update(const Subimage &subimage)
{
	auto imageInfoPtr = mTextureUnrendered.allocate();
	auto *texture = imageInfoPtr->GetTexture().get();
	Ogre::HardwarePixelBufferSharedPtr texBuf = texture->getBuffer();

	texBuf->lock(Ogre::HardwareBuffer::HBL_DISCARD);
	const auto &texturePixelBox = texBuf->getCurrentLock();

	// TODO: Does Ogre support any multiplane formats?
	auto &image = subimage.GetWholeImage();
	const auto &plane = image.GetPlane(0);
	const auto dataSlice = subimage.GetPlaneDataSlice(0);
	auto bufferSliced = dataSlice(plane.Buffer.ToArrayProxy());

	//const auto pixelDataSize = Ogre::PixelUtil::getNumElemBytes(texture->getFormat());

	copy(bufferSliced.begin(), bufferSliced.end(), (std::byte *)(texturePixelBox.data));

	texBuf->unlock();
	mTextureRendered = shared_ptr<Ogre::GL3PlusTexture>(shared_ptr<ViewImageInfo>(move(imageInfoPtr)), texture);
}

LayerViewImage RlLayer::ViewInfo::Render(const Space &viewerSpace, const Space &rlLayerSpace, const OpticalView &opticalView)
{
	return
		LayerViewImage
		(
			rlLayerSpace.OffsetBy(opticalView.GetCenter()).GetRelationPose(viewerSpace).value(),
			opticalView.GetIntrinsic().GetFov(),
			mApproximateDepth,
			ImageHandle(mTextureRendered)
		);
}

RlLayer::RlLayer
(
	Space space,
	shared_ptr<SourcePin> passthroughVideo, FrameOpticalState optics,
	Length approximateDepth
) :
	mSpace(space),
	mPassthroughVideo(move(passthroughVideo)),
	mOpticsUncorrected(move(optics)),
	mOpticsCorrector(mOpticsUncorrected),
	mOpticsCorrected(mOpticsCorrector.GetOutputState()),
	mVideoInput(mVideoPostFilter.Open(mVideoTee.CreateSourcePin())),
	mApproximateDepth(approximateDepth),
	mRenderInterval(quantity<si::time>::from_value(numeric_limits<double>::infinity())),
	mCurrentFrame(unique_ptr<Frame>(nullptr))
{
	mVideoTee.Connect
	(
		mGauge.Connect
		(
			make_shared<Kros::Aux::Media::Video::Codecs::OpencvCodec>(ImageEncoding::R8G8B8A8)->Connect(mOpticsCorrector.Connect(mPassthroughVideo))
		)
	);

	mVideoInput->SetConsumerForAll(bind(( void (RlLayer::*)(poly_any<Message>) )&RlLayer::HandleMessage, this, _1));
}

RlLayer::~RlLayer()
{
}

Space RlLayer::GetSpace() const
{
	return mSpace;
}

const FrameOpticalState &RlLayer::GetCorrectedOptics() const
{
	return mOpticsCorrected;
}

shared_ptr<Media::SourcePin> RlLayer::CreateVideoPin()
{
	return mVideoTee.CreateSourcePin();
}

unique_ptr<Media::InStream> RlLayer::OpenVideo()
{
	return make_shared<Media::Filters::Queue>(2)->Open(CreateVideoPin());
}

void RlLayer::SetVideoPostFilter(unique_ptr<Media::Filter> filter)
{
	mVideoPostFilter.SetFilter(move(filter));
}

quantity<si::frequency> RlLayer::GetVideoFramerate() const
{
	return mGauge.GetVideoFrameRate();
}

quantity<si::frequency> RlLayer::GetRenderFramerate() const
{
	return 1.0/mRenderInterval;
}

quantity<si::time> RlLayer::GetVideoLatency() const
{
	return mGauge.GetVideoLatency();
}

Length RlLayer::GetApproximateDepth() const
{
	return mApproximateDepth;
}

void RlLayer::HandleMessage(poly_any<Message> message)
{
	if (any_cast<FormatChange>(&message))
		HandleMessage(poly_any<FormatChange>(move(message)));
	else if (any_cast<Frame>(&message))
		HandleMessage(poly_any<Frame>(move(message)));
	else if (any_cast<EndOfStream>(&message))
		HandleMessage(poly_any<EndOfStream>(move(message)));
	else
		throw invalid_argument("Message type not supported.");
}

void RlLayer::HandleMessage(poly_any<FormatChange> formatChange)
{
	const auto &streamFormat = formatChange->GetStreamFormat().get();

	if (auto intraframeFormat = dynamic_cast<const IntraframeFormat *>(&streamFormat))
	{
		const auto &frameFormat = intraframeFormat->GetFrameFormat();
		const auto &stereoFormat = frameFormat.GetStereoFormat();
		const PixelImageEncoding imageEncoding = PixelImageEncodingInfo::TryGet(frameFormat.GetImageFormat().GetEncoding()).value();
		unique_lock lock(mMutex);

		mViewInfos.clear();

		for (const auto channel : frameFormat.GetStereoChannels())
		{
			const auto resolution = stereoFormat.GetResolution(channel);

			mViewInfos.emplace(channel, make_unique<ViewInfo>(resolution, imageEncoding, mApproximateDepth));
		}
	}
}

void RlLayer::HandleMessage(poly_any<Frame> frame)
{
	unique_lock lock(mMutex);

	mCurrentFrame = move(frame);
}

void RlLayer::HandleMessage(poly_any<EndOfStream> eos)
{
	unique_lock lock(mMutex);

	mCurrentFrame = poly_any<Frame>(unique_ptr<Frame>(nullptr));
}

LayerFrame RlLayer::Render(const Viewer *viewer)
{
	const auto &viewerPose = viewer->GetSpace();
	LayerFrame frame(viewer->GetSpace());

	unique_lock lock(mMutex);

	if (!mCurrentFrame.has_value())
	{
		for (const auto &view : viewer->GetViews())
			frame.SetViewImage(view, LayerViewImage());

		return frame;
	}

	for (const auto channel : mCurrentFrame->GetStereoChannels())
		mViewInfos.at(channel)->Update(mCurrentFrame->GetSubimage(channel));

	const auto &opticalState = mOpticsCorrector.GetInputState();
	
	for (const auto &view : viewer->GetViews())
	{
		StereoChannel channel;

		switch (view->GetChannel().value_or(StereoChannel::Center))
		{
			case StereoChannel::Center:
				if (mViewInfos.count(StereoChannel::Center))
					channel = StereoChannel::Center;
				else if (mViewInfos.count(StereoChannel::Right))
					channel = StereoChannel::Right;
				else if (mViewInfos.count(StereoChannel::Left))
					channel = StereoChannel::Left;
				else
					throw logic_error("Passthrough video does not have required stereo channels.");
				break;
			case StereoChannel::Left:
				if (mViewInfos.count(StereoChannel::Left))
					channel = StereoChannel::Left;
				else if (mViewInfos.count(StereoChannel::Center))
					channel = StereoChannel::Center;
				else if (mViewInfos.count(StereoChannel::Right))
					channel = StereoChannel::Right;
				else
					throw logic_error("Passthrough video does not have required stereo channels.");
				break;
			case StereoChannel::Right:
				if (mViewInfos.count(StereoChannel::Right))
					channel = StereoChannel::Right;
				else if (mViewInfos.count(StereoChannel::Center))
					channel = StereoChannel::Center;
				else if (mViewInfos.count(StereoChannel::Left))
					channel = StereoChannel::Left;
				else
					throw logic_error("Passthrough video does not have required stereo channels.");
				break;
			default:
				throw invalid_argument("Invalid enum value.");
		}

		frame.SetViewImage(view, mViewInfos.at(channel)->Render(viewerPose, mSpace, opticalState.GetView(channel)));
	}

	// Record render time and interval from last render time.
	const auto renderTime = steady_clock::now();
	if (mRenderTimeLast)
		mRenderInterval = duration_cast<duration<double>>(renderTime - *mRenderTimeLast).count() * si::seconds;
	mRenderTimeLast = renderTime;

	return frame;
}
