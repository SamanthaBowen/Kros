#include "MediapipeHandsController.hpp"

#include <boost/accumulators/accumulators.hpp>
#include <boost/accumulators/statistics/mean.hpp>
#include <boost/accumulators/statistics/variance.hpp>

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
using namespace boost::accumulators;
using namespace boost::qvm;
using namespace boost::units;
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

namespace
{
	using DepthZRatioAccumulatorSet =
		boost::accumulators::accumulator_set
		<
			double,
			boost::accumulators::features
			<
				boost::accumulators::tag::mean,
				boost::accumulators::tag::variance
			>
		>;
}

struct MediapipeHandsController::Impl
{
	shared_ptr<RlLayer> RlLayer;
	unique_ptr<InStream> VideoInput;
	enum_map<StereoChannel, Hands> MediapipeSolutions;
	mutex Mutex;

	poly_any<Video::Frame> CurrentFrame;
	unordered_map<Handedness, enum_map<StereoChannel, mediapipe_solutions::HandNormalizedLandmarkList>> Landmarks;
	bool LandmarksUpdated;

	unordered_map<mediapipe_solutions::HandLandmark, DepthZRatioAccumulatorSet>
	DepthZRatioAccumulatorSets;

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
	VideoInput(OpenVideo(RlLayer->CreateVideoPin())),
	LandmarksUpdated(false)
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

	if (LandmarksUpdated)
		return;

	if (CurrentFrame.has_value())
	{
		auto frame = move(CurrentFrame);

		for (const auto channel : frame->GetStereoChannels())
		{
			auto subimage = move(frame->GetSubimage(channel));

			unique_ptr<mediapipe::ImageFrame> mediapipeImageFrame;

			if (subimage.GetIsWholeImage())
				mediapipeImageFrame = ToMediapipe(move(subimage.GetWholeImage()));
			else
				throw logic_error("Internal Kros Error: Subimages not yet supported for hand tracking.");

			auto result = MediapipeSolutions[channel].Process(move(mediapipeImageFrame));

			if (result.count(mediapipe_solutions::Handedness::LEFT))
			{
				if (Landmarks[mediapipe_solutions::Handedness::LEFT].count(channel))
					Landmarks[mediapipe_solutions::Handedness::LEFT].at(channel) = move(result.at(mediapipe_solutions::Handedness::LEFT));
				else
					Landmarks[mediapipe_solutions::Handedness::LEFT].emplace(channel, move(result.at(mediapipe_solutions::Handedness::LEFT)));
			}
			else
				Landmarks.erase(mediapipe_solutions::Handedness::LEFT);

			if (result.count(mediapipe_solutions::Handedness::RIGHT))
			{
				if (Landmarks[mediapipe_solutions::Handedness::RIGHT].count(channel))
					Landmarks[mediapipe_solutions::Handedness::RIGHT].at(channel) = move(result.at(mediapipe_solutions::Handedness::RIGHT));
				else
					Landmarks[mediapipe_solutions::Handedness::RIGHT].emplace(channel, move(result.at(mediapipe_solutions::Handedness::RIGHT)));
			}
			else
				Landmarks.erase(mediapipe_solutions::Handedness::RIGHT);
		}

		LandmarksUpdated = true;
	}
}

void MediapipeHandsController::Impl::HandleMessageImpl(poly_any<EndOfStream> endOfStream)
{
	unique_lock lock(Mutex);

	CurrentFrame = poly_any<Frame>();
	Landmarks.clear();
	LandmarksUpdated = true;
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
	void Clear(Site &site) { site.GetSpaceOrigin()->UpdateNull(); }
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

	optional<vec<Length, 3>> ToAbsolute
	(
		const FrameOpticalState &optics, const enum_map<StereoChannel, mediapipe_solutions::HandNormalizedLandmarkList> &landmarks,
		HandLandmark handLandmark
	)
	{
		// TODO: Landmark Z in range [0, ?) with Wrist.Z = 0 and 1 = ?
		enum_map<StereoChannel, vec<double, 2>> imageCoordinates;

		for (const auto &landmarksByChannel : landmarks)
		{
			const auto &landmark = landmarksByChannel.second.landmark(handLandmark);
			imageCoordinates.emplace(landmarksByChannel.first, vec<double, 2> { landmark.x() - 0.5, 0.5 - landmark.y() });
		}
		
		return optics.TryGetProjectionPoint(imageCoordinates);
	}

	void Translate
	(
		const Space &skeletonSpace,
		const optional<Pose> &pose, Site &kros
	)
	{
		if (pose)
			kros.GetSpaceOrigin()->Update(skeletonSpace, SpaceRelation::GetDynamicRelation(*pose));
		else
			Clear(kros);
	}

	quat<double> GetDirectionOrientation(vec<double, 3> direction)
	{
		normalize(direction);

		const auto v0 = vec<double, 3> { 0, 1, 0 };
		const auto axis = cross(v0, direction);
		const auto angle = acos(dot(v0, direction));

		return rot_quat(axis, angle);
	}

	quat<double> GetDirectionOrientation(vec<Length, 3> direction)
	{
		return GetDirectionOrientation(vec<double, 3>(normalized(direction)));
	}

	optional<Pose> MakePose
	(
		const FrameOpticalState &optics, const enum_map<StereoChannel, mediapipe_solutions::HandNormalizedLandmarkList> &landmarks,
		optional<Pose> parent, HandLandmark handLandmark
	)
	{
		if (parent)
		{
			if (const auto position = ToAbsolute(optics, landmarks, handLandmark))
			{
				return
					Pose
					(
						*position,
						parent->Orientation * GetDirectionOrientation(inverse(parent->Orientation) * (*position - parent->Position))
					);
			}
			else
				return nullopt;
		}
		else
			return nullopt;
	}

	void AccumulateZRatios
	(
		unordered_map<mediapipe_solutions::HandLandmark, DepthZRatioAccumulatorSet> &accumulatorSets,
		const Space &skeletonSpace,
		const Pose &opticalViewPose, Pose::Length wristDepth,
		const mediapipe_solutions::HandNormalizedLandmarkList &mp,
		mediapipe_solutions::HandLandmark landmark,
		const Site &kros,
		string_view name
	)
	{
		if (const auto sitePose = kros.GetSpace().GetRelationPose(skeletonSpace))
		{
			const auto pose = sitePose->RelativeTo(opticalViewPose);
			const auto depth = Z(pose.Position) - wristDepth;
			const auto z = mp.landmark(landmark).z();

			accumulatorSets[landmark]((depth/z).value());
		}
	}

	void AccumulateZRatios
	(
		unordered_map<mediapipe_solutions::HandLandmark, DepthZRatioAccumulatorSet> &accumulatorSets,
		const Space &skeletonSpace, const OpticalView &optics,
		const mediapipe_solutions::HandNormalizedLandmarkList &mp,
		const Arm &kros
	)
	{
		const auto opticalPose = optics.GetCenter();
		
		const auto wristSitePose = kros.Wrist.GetSpace().GetRelationPose(skeletonSpace);
		
		if (!wristSitePose)
			return;
		
		const auto wristPose = wristSitePose->RelativeTo(opticalPose);
		const auto wristDepth = Z(wristPose.Position);
		
		AccumulateZRatios(accumulatorSets, skeletonSpace, opticalPose, wristDepth, mp, HandLandmark::THUMB_CMC, kros.Hand.Thumb.Cmc, "Thumb  CMC");
		AccumulateZRatios(accumulatorSets, skeletonSpace, opticalPose, wristDepth, mp, HandLandmark::THUMB_MCP, kros.Hand.Thumb.Mcp, "Thumb  MCP");
		AccumulateZRatios(accumulatorSets, skeletonSpace, opticalPose, wristDepth, mp, HandLandmark::THUMB_IP, kros.Hand.Thumb.Ip, "Thumb  IP ");
		AccumulateZRatios(accumulatorSets, skeletonSpace, opticalPose, wristDepth, mp, HandLandmark::THUMB_TIP, kros.Hand.Thumb.Tip, "Thumb  Tip");

		AccumulateZRatios(accumulatorSets, skeletonSpace, opticalPose, wristDepth, mp, HandLandmark::INDEX_FINGER_MCP, kros.Hand.FirstFinger.Mcp, "Index  MCP");
		AccumulateZRatios(accumulatorSets, skeletonSpace, opticalPose, wristDepth, mp, HandLandmark::INDEX_FINGER_PIP, kros.Hand.FirstFinger.Pip, "Index  PIP");
		AccumulateZRatios(accumulatorSets, skeletonSpace, opticalPose, wristDepth, mp, HandLandmark::INDEX_FINGER_DIP, kros.Hand.FirstFinger.Dip, "Index  DIP");
		AccumulateZRatios(accumulatorSets, skeletonSpace, opticalPose, wristDepth, mp, HandLandmark::INDEX_FINGER_TIP, kros.Hand.FirstFinger.Tip, "Index  Tip");

		AccumulateZRatios(accumulatorSets, skeletonSpace, opticalPose, wristDepth, mp, HandLandmark::MIDDLE_FINGER_MCP, kros.Hand.SecondFinger.Mcp, "Middle MCP");
		AccumulateZRatios(accumulatorSets, skeletonSpace, opticalPose, wristDepth, mp, HandLandmark::MIDDLE_FINGER_PIP, kros.Hand.SecondFinger.Pip, "Middle PIP");
		AccumulateZRatios(accumulatorSets, skeletonSpace, opticalPose, wristDepth, mp, HandLandmark::MIDDLE_FINGER_DIP, kros.Hand.SecondFinger.Dip, "Middle DIP");
		AccumulateZRatios(accumulatorSets, skeletonSpace, opticalPose, wristDepth, mp, HandLandmark::MIDDLE_FINGER_TIP, kros.Hand.SecondFinger.Tip, "Middle Tip");

		AccumulateZRatios(accumulatorSets, skeletonSpace, opticalPose, wristDepth, mp, HandLandmark::RING_FINGER_MCP, kros.Hand.ThirdFinger.Mcp, "Ring   MCP");
		AccumulateZRatios(accumulatorSets, skeletonSpace, opticalPose, wristDepth, mp, HandLandmark::RING_FINGER_PIP, kros.Hand.ThirdFinger.Pip, "Ring   PIP");
		AccumulateZRatios(accumulatorSets, skeletonSpace, opticalPose, wristDepth, mp, HandLandmark::RING_FINGER_DIP, kros.Hand.ThirdFinger.Dip, "Ring   DIP");
		AccumulateZRatios(accumulatorSets, skeletonSpace, opticalPose, wristDepth, mp, HandLandmark::RING_FINGER_TIP, kros.Hand.ThirdFinger.Tip, "Ring   Tip");

		AccumulateZRatios(accumulatorSets, skeletonSpace, opticalPose, wristDepth, mp, HandLandmark::PINKY_MCP, kros.Hand.ForthFinger.Mcp, "Pinky  MCP");
		AccumulateZRatios(accumulatorSets, skeletonSpace, opticalPose, wristDepth, mp, HandLandmark::PINKY_PIP, kros.Hand.ForthFinger.Pip, "Pinky  PIP");
		AccumulateZRatios(accumulatorSets, skeletonSpace, opticalPose, wristDepth, mp, HandLandmark::PINKY_DIP, kros.Hand.ForthFinger.Dip, "Pinky  DIP");
		AccumulateZRatios(accumulatorSets, skeletonSpace, opticalPose, wristDepth, mp, HandLandmark::PINKY_TIP, kros.Hand.ForthFinger.Tip, "Pinky  Tip");
	}

	void Translate
	(
		const Space &skeletonSpace,
		const FrameOpticalState &optics, const enum_map<StereoChannel, mediapipe_solutions::HandNormalizedLandmarkList> &mp,
		Arm &kros
	)
	{
		const auto wristPosition = ToAbsolute(optics, mp, HandLandmark::WRIST);
		const auto middleMcpPosition = ToAbsolute(optics, mp, HandLandmark::MIDDLE_FINGER_MCP);
		
		if (!(wristPosition and middleMcpPosition))
		{
			Clear(kros);
			return;
		}
		
		const vec<double, 3> handDirection = normalized(*middleMcpPosition - *wristPosition);

		const auto wristPose = Pose(*wristPosition, GetDirectionOrientation(handDirection));

		const auto thumbCmcPose = MakePose(optics, mp, wristPose, HandLandmark::THUMB_CMC);
		const auto thumbMcpPose = MakePose(optics, mp, thumbCmcPose, HandLandmark::THUMB_MCP);
		const auto thumbIpPose = MakePose(optics, mp, thumbMcpPose, HandLandmark::THUMB_IP);
		const auto thumbTipPose = MakePose(optics, mp, thumbIpPose, HandLandmark::THUMB_TIP);

		const auto indexMcpPose = MakePose(optics, mp, wristPose, HandLandmark::INDEX_FINGER_MCP);
		const auto indexPipPose = MakePose(optics, mp, indexMcpPose, HandLandmark::INDEX_FINGER_PIP);
		const auto indexDipPose = MakePose(optics, mp, indexPipPose, HandLandmark::INDEX_FINGER_DIP);
		const auto indexTipPose = MakePose(optics, mp, indexDipPose, HandLandmark::INDEX_FINGER_TIP);

		const auto middleMcpPose = Pose(*middleMcpPosition, wristPose.Orientation);
		const auto middlePipPose = MakePose(optics, mp, middleMcpPose, HandLandmark::MIDDLE_FINGER_PIP);
		const auto middleDipPose = MakePose(optics, mp, middlePipPose, HandLandmark::MIDDLE_FINGER_DIP);
		const auto middleTipPose = MakePose(optics, mp, middleDipPose, HandLandmark::MIDDLE_FINGER_TIP);

		const auto ringMcpPose = MakePose(optics, mp, wristPose, HandLandmark::RING_FINGER_MCP);
		const auto ringPipPose = MakePose(optics, mp, ringMcpPose, HandLandmark::RING_FINGER_PIP);
		const auto ringDipPose = MakePose(optics, mp, ringPipPose, HandLandmark::RING_FINGER_DIP);
		const auto ringTipPose = MakePose(optics, mp, ringDipPose, HandLandmark::RING_FINGER_TIP);

		const auto pinkyMcpPose = MakePose(optics, mp, wristPose, HandLandmark::PINKY_MCP);
		const auto pinkyPipPose = MakePose(optics, mp, pinkyMcpPose, HandLandmark::PINKY_PIP);
		const auto pinkyDipPose = MakePose(optics, mp, pinkyPipPose, HandLandmark::PINKY_DIP);
		const auto pinkyTipPose = MakePose(optics, mp, pinkyDipPose, HandLandmark::PINKY_TIP);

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

	void Translate
	(
		const unordered_map<Handedness, enum_map<StereoChannel, mediapipe_solutions::HandNormalizedLandmarkList>> &mp,
		Skeleton &kros, const FrameOpticalState &optics
	)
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

	if (exchange(mImpl->LandmarksUpdated, false))
	{
		const auto &optics = mImpl->RlLayer->GetCorrectedOptics();
		auto &skeleton = GetSkeletonImpl();

		Translate(mImpl->Landmarks, skeleton, optics);

		/*
		const auto &skeletonSpace = skeleton.GetSpace();

		for (const auto &mpByHand : mImpl->Landmarks)
		{
			const Arm *krosArm = nullptr;

			switch (mpByHand.first)
			{
				case mediapipe_solutions::Handedness::LEFT:
					krosArm = &skeleton.LeftArm;
					break;
				case mediapipe_solutions::Handedness::RIGHT:
					krosArm = &skeleton.RightArm;
					break;
				default:
					throw logic_error("Internal Kros Error: Invalid Hand");
					break;
			}

			for (const auto &mpByChannel : mpByHand.second)
			{
				const auto channel = mpByChannel.first;
				AccumulateZRatios(mImpl->DepthZRatioAccumulatorSets, skeletonSpace, optics.GetView(channel), mpByChannel.second, *krosArm);
			}
		}

		cout << "Depth/Z Ratios" << endl;

		for (const auto &landmark : mImpl->DepthZRatioAccumulatorSets)
		{
			cout << "\t";

			switch (landmark.first)
			{
				case HandLandmark::THUMB_CMC:
					cout << "Thumb  CMC";
					break;
				case HandLandmark::THUMB_MCP:
					cout << "Thumb  MCP";
					break;
				case HandLandmark::THUMB_IP:
					cout << "Thumb  IP ";
					break;
				case HandLandmark::THUMB_TIP:
					cout << "Thumb  TIP";
					break;
				case HandLandmark::INDEX_FINGER_MCP:
					cout << "Index  MCP";
					break;
				case HandLandmark::INDEX_FINGER_PIP:
					cout << "Index  PIP";
					break;
				case HandLandmark::INDEX_FINGER_DIP:
					cout << "Index  DIP";
					break;
				case HandLandmark::INDEX_FINGER_TIP:
					cout << "Index  TIP";
					break;
				case HandLandmark::MIDDLE_FINGER_MCP:
					cout << "Middle MCP";
					break;
				case HandLandmark::MIDDLE_FINGER_PIP:
					cout << "Middle PIP";
					break;
				case HandLandmark::MIDDLE_FINGER_DIP:
					cout << "Middle DIP";
					break;
				case HandLandmark::MIDDLE_FINGER_TIP:
					cout << "Middle TIP";
					break;
				case HandLandmark::RING_FINGER_MCP:
					cout << "Ring   MCP";
					break;
				case HandLandmark::RING_FINGER_PIP:
					cout << "Ring   PIP";
					break;
				case HandLandmark::RING_FINGER_DIP:
					cout << "Ring   DIP";
					break;
				case HandLandmark::RING_FINGER_TIP:
					cout << "Ring   TIP";
					break;
				case HandLandmark::PINKY_MCP:
					cout << "Pinky  MCP";
					break;
				case HandLandmark::PINKY_PIP:
					cout << "Pinky  PIP";
					break;
				case HandLandmark::PINKY_DIP:
					cout << "Pinky  DIP";
					break;
				case HandLandmark::PINKY_TIP:
					cout << "Pinky  TIP";
					break;
				default:
					cout << "??????????";
					break;
			}

			cout << ": " "μ=" << mean(landmark.second) << "m" ", " "σ=" << sqrt(variance(landmark.second)) << "m" << endl;
		}
		*/
	}
}
