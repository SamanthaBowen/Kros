#include "MediapipeHandsController.hpp"

#include <mediapipe-solutions/hands/hands.h>

#include <Kros/Aux/Media/Filters/Queue.hpp>
#include <Kros/Aux/Media/Control/EndOfStream.hpp>
#include <Kros/Aux/Media/Control/FormatChange.hpp>
#include <Kros/Aux/Media/Video/Frame.hpp>
#include <Kros/Aux/Media/Video/Codecs/OpencvCodec.hpp>

#include <Kros/XrUi/Geometry/Quantities.hpp>
#include <Kros/XrUi/Input/Skeletons/Skeleton.hpp>

#include "detail/MediapipeInterop.hpp"

using namespace std;
using namespace std::placeholders;
using namespace boost::qvm;
using namespace mediapipe_solutions;
using namespace Kros::Utils;
using namespace Kros::Utils::Geometry;

using namespace Kros::Aux::Media;
using namespace Kros::Aux::Media::Filters;
using namespace Kros::Aux::Media::Control;
using namespace Kros::Aux::Media::Video;
using namespace Kros::Aux::Media::Video::Codecs;
using namespace Kros::Aux::Media::Video::Optics;

using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Input::Skeletons;
using namespace Kros::XrUi::Layers;
using namespace Kros::Sdk::Simulator::Controllers;
using namespace Kros::Sdk::Simulator::Controllers::detail;

struct MediapipeHandsController::Impl
{
	shared_ptr<RlLayer> RlLayer;
	unique_ptr<InStream> VideoInput;
	Hands MediapipeSolution;
	mutex Mutex;

	poly_any<Video::Frame> CurrentFrame;

	Impl(shared_ptr<class RlLayer> rlLayer);

	void HandleMessage(poly_any<Message> message);
	void HandleMessageImpl(poly_any<FormatChange> formatChange);
	void HandleMessageImpl(poly_any<Frame> frame);
	void HandleMessageImpl(poly_any<EndOfStream> endOfStream);
};

namespace
{
	unique_ptr<InStream> OpenVideo(shared_ptr<SourcePin> sourcePin)
	{
		return
			make_shared<Queue>(2)->Open
			(
				make_shared<OpencvCodec>(ImageEncoding::R8G8B8)->Connect(sourcePin)
			);
	}
}

MediapipeHandsController::Impl::Impl(shared_ptr<class RlLayer> rlLayer) :
	RlLayer(move(rlLayer)),
	VideoInput(OpenVideo(RlLayer->CreateVideoPin()))
{
	VideoInput->SetConsumerForAll(bind(&MediapipeHandsController::Impl::HandleMessage, this, _1));
}

void MediapipeHandsController::Impl::HandleMessage(poly_any<Message> message)
{
	if (any_cast<FormatChange>(&message))
		HandleMessageImpl(poly_any<FormatChange>(move(message)));
	else if (any_cast<Frame>(&message))
		HandleMessageImpl(poly_any<Frame>(move(message)));
	else if (any_cast<EndOfStream>(&message))
		HandleMessageImpl(poly_any<EndOfStream>(move(message)));
	else
		throw invalid_argument("Message type not supported.");
}

void MediapipeHandsController::Impl::HandleMessageImpl(poly_any<FormatChange> formatChange)
{
}

void MediapipeHandsController::Impl::HandleMessageImpl(poly_any<Frame> frame)
{
	unique_lock lock(Mutex);

	CurrentFrame = move(frame);
}

void MediapipeHandsController::Impl::HandleMessageImpl(poly_any<EndOfStream> endOfStream)
{
	unique_lock lock(Mutex);

	CurrentFrame = poly_any<Frame>();
}

MediapipeHandsController::MediapipeHandsController(shared_ptr<RlLayer> rlLayer) :
	mImpl(make_unique<Impl>(move(rlLayer)))
{
}

MediapipeHandsController::~MediapipeHandsController()
{
}

namespace
{
	void Clear(Joint &joint) { joint.GetSpaceOrigin()->UpdateNull(); }
	void Clear(EndSite &endSite) { endSite.GetSpaceOrigin()->UpdateNull(); }
	void Clear(HandSurface &handSurface) { Clear(handSurface.Center); }

	void Clear(Thumb &thumb)
	{
		Clear(thumb.Cmc);
		//Clear(thumb.Metacarpal);
		Clear(thumb.Mcp);
		//Clear(thumb.ProximalPhalanx);
		Clear(thumb.Ip);
		//Clear(thumb.DistalPhalanx);
		Clear(thumb.Tip);
	}

	void Clear(Finger &finger)
	{
		Clear(finger.Cmc);
		//Clear(finger.Metacarpal);
		Clear(finger.Mcp);
		//Clear(finger.ProximalPhalanx);
		Clear(finger.Pip);
		//Clear(finger.IntermediatePhalanx);
		Clear(finger.Dip);
		//Clear(finger.DistalPhalanx);
		Clear(finger.Tip);
	}

	void Clear(Hand &hand)
	{
		//Clear(hand.Carpus);
		Clear(hand.Palm);
		Clear(hand.Back);
		Clear(hand.Thumb);
		Clear(hand.FirstFinger);
		Clear(hand.SecondFinger);
		Clear(hand.ThirdFinger);
		Clear(hand.ForthFinger);
	}

	void Clear(Arm &arm)
	{
		Clear(arm.Shoulder);
		Clear(arm.Elbow);
		//Clear(arm.Forearm);
		Clear(arm.Wrist);
		Clear(arm.Hand);
	}

	void Clear(Skeleton &skeleton)
	{
		Clear(skeleton.LeftArm);
		Clear(skeleton.RightArm);
	}

	vec<Length, 3> ToAbsolute(mediapipe::NormalizedLandmark landmark, const OpticalView &optics)
	{
		return optics.GetProjectionPoint({ landmark.x(), landmark.y(), landmark.z() });
	}

	void Translate
	(
		const Space &skeletonSpace,
		const Pose &pose, Site &kros
	)
	{
		kros.GetSpaceOrigin()->Update(skeletonSpace, SpaceRelation::GetDynamicRelation(pose));
	}

	quat<double> GetDirectionOrientation(vec<double, 3> direction)
	{
		normalize(direction);

		const auto v0 = vec<double, 3> { 0, 0, -1 };
		const auto axis = cross(v0, direction);
		const auto angle = acos(dot(v0, direction));

		return rot_quat(axis, angle);
	}

	quat<double> GetDirectionOrientation(vec<Length, 3> direction)
	{
		return GetDirectionOrientation(vec<double, 3>(normalized(direction)));
	}

	Pose MakePose(const OpticalView &optics, Pose parent, const mediapipe::NormalizedLandmark &landmark)
	{
		const auto position = ToAbsolute(landmark, optics);

		return
			Pose
			(
				position,
				GetDirectionOrientation(inverse(parent.Orientation) * (position - parent.Position)) * parent.Orientation
			);
	}

	void Translate
	(
		const Space &skeletonSpace, const OpticalView &optics,
		const HandNormalizedLandmarkList &mp, Arm &kros
	)
	{
		const auto wristPosition = ToAbsolute(mp.landmark(HandLandmark::WRIST), optics);
		const auto middleMcpPosition = ToAbsolute(mp.landmark(HandLandmark::MIDDLE_FINGER_MCP), optics);
		const vec<double, 3> handDirection = normalized(middleMcpPosition - wristPosition);

		const auto wristPose = Pose(wristPosition, GetDirectionOrientation(handDirection));
		
		const auto thumbCmcPose = MakePose(optics, wristPose, mp.landmark(HandLandmark::THUMB_CMC));
		const auto thumbMcpPose = MakePose(optics, thumbCmcPose, mp.landmark(HandLandmark::THUMB_MCP));
		const auto thumbIpPose = MakePose(optics, thumbMcpPose, mp.landmark(HandLandmark::THUMB_IP));
		const auto thumbTipPose = MakePose(optics, thumbIpPose, mp.landmark(HandLandmark::THUMB_TIP));

		const auto indexMcpPose = MakePose(optics, wristPose, mp.landmark(HandLandmark::INDEX_FINGER_MCP));
		const auto indexPipPose = MakePose(optics, indexMcpPose, mp.landmark(HandLandmark::INDEX_FINGER_PIP));
		const auto indexDipPose = MakePose(optics, indexPipPose, mp.landmark(HandLandmark::INDEX_FINGER_DIP));
		const auto indexTipPose = MakePose(optics, indexDipPose, mp.landmark(HandLandmark::INDEX_FINGER_TIP));

		const auto middleMcpPose = Pose(middleMcpPosition, wristPose.Orientation);
		const auto middlePipPose = MakePose(optics, middleMcpPose, mp.landmark(HandLandmark::MIDDLE_FINGER_PIP));
		const auto middleDipPose = MakePose(optics, middlePipPose, mp.landmark(HandLandmark::MIDDLE_FINGER_DIP));
		const auto middleTipPose = MakePose(optics, middleDipPose, mp.landmark(HandLandmark::MIDDLE_FINGER_TIP));

		const auto ringMcpPose = MakePose(optics, wristPose, mp.landmark(HandLandmark::RING_FINGER_MCP));
		const auto ringPipPose = MakePose(optics, ringMcpPose, mp.landmark(HandLandmark::RING_FINGER_PIP));
		const auto ringDipPose = MakePose(optics, ringPipPose, mp.landmark(HandLandmark::RING_FINGER_DIP));
		const auto ringTipPose = MakePose(optics, ringDipPose, mp.landmark(HandLandmark::RING_FINGER_TIP));

		const auto pinkyMcpPose = MakePose(optics, wristPose, mp.landmark(HandLandmark::PINKY_MCP));
		const auto pinkyPipPose = MakePose(optics, pinkyMcpPose, mp.landmark(HandLandmark::PINKY_PIP));
		const auto pinkyDipPose = MakePose(optics, pinkyPipPose, mp.landmark(HandLandmark::PINKY_DIP));
		const auto pinkyTipPose = MakePose(optics, pinkyDipPose, mp.landmark(HandLandmark::PINKY_TIP));

		Translate(skeletonSpace, wristPose, kros.Wrist);

		Translate(skeletonSpace, thumbCmcPose, kros.Hand.Thumb.Cmc);
		Translate(skeletonSpace, thumbMcpPose, kros.Hand.Thumb.Mcp);
		Translate(skeletonSpace, thumbIpPose, kros.Hand.Thumb.Ip);
		Translate(skeletonSpace, thumbTipPose, kros.Hand.Thumb.Tip);

		Translate(skeletonSpace, wristPose, kros.Hand.FirstFinger.Cmc);
		Translate(skeletonSpace, indexMcpPose, kros.Hand.FirstFinger.Mcp);
		Translate(skeletonSpace, indexPipPose, kros.Hand.FirstFinger.Pip);
		Translate(skeletonSpace, indexDipPose, kros.Hand.FirstFinger.Dip);
		Translate(skeletonSpace, indexTipPose, kros.Hand.FirstFinger.Tip);

		Translate(skeletonSpace, wristPose, kros.Hand.SecondFinger.Cmc);
		Translate(skeletonSpace, middleMcpPose, kros.Hand.SecondFinger.Mcp);
		Translate(skeletonSpace, middlePipPose, kros.Hand.SecondFinger.Pip);
		Translate(skeletonSpace, middleDipPose, kros.Hand.SecondFinger.Dip);
		Translate(skeletonSpace, middleTipPose, kros.Hand.SecondFinger.Tip);

		Translate(skeletonSpace, wristPose, kros.Hand.ThirdFinger.Cmc);
		Translate(skeletonSpace, ringMcpPose, kros.Hand.ThirdFinger.Mcp);
		Translate(skeletonSpace, ringPipPose, kros.Hand.ThirdFinger.Pip);
		Translate(skeletonSpace, ringDipPose, kros.Hand.ThirdFinger.Dip);
		Translate(skeletonSpace, ringTipPose, kros.Hand.ThirdFinger.Tip);

		Translate(skeletonSpace, wristPose, kros.Hand.ForthFinger.Cmc);
		Translate(skeletonSpace, pinkyMcpPose, kros.Hand.ForthFinger.Mcp);
		Translate(skeletonSpace, pinkyPipPose, kros.Hand.ForthFinger.Pip);
		Translate(skeletonSpace, pinkyDipPose, kros.Hand.ForthFinger.Dip);
		Translate(skeletonSpace, pinkyTipPose, kros.Hand.ForthFinger.Tip);
	}

	void Translate(const unordered_map<Handedness, mediapipe_solutions::HandNormalizedLandmarkList> &mp, Skeleton &kros, const OpticalView &optics)
	{
		const auto &skeletonSpace = kros.GetSpace();

		if (mp.count(mediapipe_solutions::Handedness::LEFT))
			Translate(skeletonSpace, optics, mp.at(mediapipe_solutions::Handedness::LEFT), kros.LeftArm);
		else
			Clear(kros.LeftArm);

		if (mp.count(mediapipe_solutions::Handedness::RIGHT))
			Translate(skeletonSpace, optics, mp.at(mediapipe_solutions::Handedness::RIGHT), kros.RightArm);
		else
			Clear(kros.RightArm);
	}
}

void MediapipeHandsController::Update()
{
	unique_lock lock { mImpl->Mutex };

	if (mImpl->CurrentFrame.has_value())
	{
		auto frame = move(mImpl->CurrentFrame);
		StereoChannel channel;

		if (frame->GetStereoChannels().contains(StereoChannel::Center))
			channel = StereoChannel::Center;
		else if (frame->GetStereoChannels().contains(StereoChannel::Right))
			channel = StereoChannel::Right;
		else if (frame->GetStereoChannels().contains(StereoChannel::Left))
			channel = StereoChannel::Left;
		else
			throw logic_error("Internal Kros Error: Stereo Channel for hand tracking must be Center, Right, or Left.");

		auto subimage = move(frame)->GetSubimage(channel);

		unique_ptr<mediapipe::ImageFrame> mediapipeImageFrame;

		if (subimage.GetIsWholeImage())
			mediapipeImageFrame = ToMediapipe(move(subimage.GetWholeImage()));
		else
			throw logic_error("Internal Kros Error: Subimages not yet supported for hand tracking.");

		const auto result = mImpl->MediapipeSolution.Process(move(mediapipeImageFrame));
		const auto &optics = mImpl->RlLayer->GetCorrectedOptics().GetView(channel);

		Translate(result, GetSkeletonImpl(), optics);
	}
	else
		Clear(GetSkeletonImpl());
}
