/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#define BOOST_BIND_NO_PLACEHOLDERS

#include "RlLayer.hpp"

#include <functional>
#include <Kros/Aux/Media/Filters/Queue.hpp>
#include <Kros/Aux/Media/Video/IntraframeFormat.hpp>
#include <Kros/Aux/Media/Video/Codecs/OpencvCodec.hpp>

#include "Kros/XrUi/Scenes/HandlePool.hpp"
#include "Kros/XrUi/Scenes/Renderers/Renderer.hpp"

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

class RlLayer::ViewInfo
{
	public:
		ViewInfo(vec<size_t, 2> resolution, PixelImageEncoding imageEncoding, Length approximateDepth);

		void Update(const Subimage &subimage);
		LayerViewImage Render(const Space &viewerSpace, const Space &rlLayerSpace, const OpticalView &opticalView);
	private:
		Length mApproximateDepth;

		Scenes::Image2dFormat mImageFormat;
		Scenes::Image mImage;
		HandlePool<DynamicImageHandle> mTextureUnrenderedPool;
		DynamicImageHandle mTextureRendered;
};

RlLayer::ViewInfo::ViewInfo(vec<size_t, 2> resolution, PixelImageEncoding imageEncoding, Length approximateDepth) :
	mApproximateDepth(approximateDepth),
	mImageFormat(imageEncoding, { X(resolution), Y(resolution) } /* TODO: Mipmap = 1?, */),
	mImage(mImageFormat),
	mTextureUnrenderedPool
	(
		[this] () -> DynamicImageHandle
		{
			return
				Renderer::GetInstance()->MakeDynamicImage(mImageFormat, true, false);
		}
	)
{
}

void RlLayer::ViewInfo::Update(const Subimage &subimage)
{
	auto texture = mTextureUnrenderedPool.Allocate();

	// TODO: Support for multiplane formats?
	auto &image = subimage.GetWholeImage();
	const auto &plane = image.GetPlane(0);
	const auto dataSlice = subimage.GetPlaneDataSlice(0);
	auto bufferSliced = dataSlice(plane.Buffer.ToSpan());

	// TODO: Scenes::ImageView instead of copying? except ImageView is already a term in the field of rendering.
	copy(bufferSliced.begin(), bufferSliced.end(), mImage.GetPixelBuffer().GetData());
	texture.Set(mImage);

	mTextureRendered = move(texture);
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

const FrameOpticalState& RlLayer::GetCorrectedOptics() const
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
		const auto& frameFormat = intraframeFormat->GetFrameFormat();
		const auto& stereoFormat = frameFormat->GetStereoFormat();
		const PixelImageEncoding imageEncoding = PixelImageEncodingInfo::TryGet(frameFormat->GetImageFormat().get().GetEncoding()).value();
		unique_lock lock(mMutex);

		mViewInfos.clear();

		for (const auto channel : frameFormat->GetStereoChannels())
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
