#include "LeapMotionV2.hpp"

#include <OgreMatrix4.h>
#include <Leap.h>
#include "detail/LeapV2Convert.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::detail;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Input;
using namespace Unicorn::Xr::Input::Skeletons;

using namespace Unicorn::Sdk::Simulator::Controllers;
using namespace Unicorn::Sdk::Simulator::Controllers::detail;

struct LeapMotionV2::Impl :
	public Leap::Listener
{
	LeapMotionV2 *const this_;
	Leap::Controller Controller;
	int64_t NextFrameId;

	Impl(LeapMotionV2 *this_);

	virtual void onConnect(const Leap::Controller &controller) override final;
	virtual void onDisconnect(const Leap::Controller &controller) override final;
	virtual void onFrame(const Leap::Controller &controller) override final;
};

LeapMotionV2::Impl::Impl(LeapMotionV2 *this_) :
	this_(this_),
	NextFrameId(0)
{
}

void LeapMotionV2::Impl::onConnect(const Leap::Controller &controller)
{
	if (&Controller == &controller)
		this_->HandleConnected();
}

void LeapMotionV2::Impl::onDisconnect(const Leap::Controller &controller)
{
	if (&Controller == &controller)
		this_->HandleDisconnected();
}

void LeapMotionV2::Impl::onFrame(const Leap::Controller &controller)
{
	//if (&Controller == &controller)
	//	this_->Update();
}

LeapMotionV2::LeapMotionV2() :
	mImpl(make_unique<Impl>(this)),
	mConnected(false)
{
	mImpl->Controller.addListener(*mImpl);
}

LeapMotionV2::~LeapMotionV2()
{
	mImpl->Controller.removeListener(*mImpl);
}

const Skeleton &LeapMotionV2::GetSkeleton() const
{
	return mSkeleton;
}

void LeapMotionV2::SetOrigin(Space space)
{
	return mSkeleton.GetSpaceOrigin()->Update(space, SpaceRelation::GetIdentity());
}

void LeapMotionV2::HandleConnected()
{
	//mImpl->Controller.setPolicy(Leap::Controller::PolicyFlag::POLICY_BACKGROUND_FRAMES);
	//mImpl->Controller.setPolicy(Leap::Controller::PolicyFlag::POLICY_OPTIMIZE_HMD);

	mConnected = true;
}

void LeapMotionV2::HandleDisconnected()
{
	mConnected = false;
}

namespace
{
	void Translate(Skeleton &skeleton, Handedness handedness, const Leap::Bone &leap, Bone &unicorn)
	{
		const double TauDiv4 = acos(0.0);

		const auto skeletonSpace = skeleton.GetSpace();
		const quat<double> orientation = FromBasisToBoostQvm(leap.basis(), handedness) * rotx_quat(-TauDiv4);

		const auto centerPosition = ToXrPosition(leap.center());
		// TODO: const auto length = FromLeapToXrLength(leap.length());
		// TODO: leap.direction, leap.isValid, leap.width

		const auto nextSitePosition = ToXrPosition(leap.nextJoint());

		const auto midpointRelation =
			SpaceRelation::GetDynamicRelation(Pose(centerPosition, orientation));

		const auto nextSiteRelation =
			SpaceRelation::GetDynamicRelation(Pose(nextSitePosition, orientation));

		unicorn.GetMidpointSpaceOrigin()->Update(skeletonSpace, midpointRelation);
		unicorn.GetTailSite()->GetSpaceOrigin()->Update(skeletonSpace, nextSiteRelation);
	}

	void Translate(Skeleton &skeleton, Handedness handedness, Arm &arm, const Leap::Finger &leap, Thumb &unicorn)
	{
		const auto skeletonSpace = skeleton.GetSpace();
		const auto handOrientation = *arm.Wrist.GetSpace().RelativeTo(skeletonSpace).Orientation;

		const auto &leapPsuedoMetacarpal = leap.bone(Leap::Bone::TYPE_METACARPAL);
		const auto cmcJointPosition = ToXrPosition(leapPsuedoMetacarpal.prevJoint());

		const auto cmcRelation =
			SpaceRelation::GetDynamicRelation(Pose(cmcJointPosition, handOrientation));

		if (cmcRelation.GetPose())
			cout << "or"  << to_string(*cmcRelation.GetPose()) << endl;
		else
			cout << "or No Relation" << endl;

		unicorn.Cmc.GetSpaceOrigin()->Update(skeletonSpace, cmcRelation);

		// TODO: Update seems fine, but Space::RelativeTo seems broken.

		const auto cmcRelationRecovered =
			unicorn.Cmc.GetSpace().RelativeTo(skeletonSpace);

		if (cmcRelationRecovered.GetPose())
			cout << "r0"  << to_string(*cmcRelationRecovered.GetPose()) << endl;
		else
			cout << "r0 No Relation" << endl;

		const auto arbitraryPose =
			Pose
			(
				Length::from_value(1.0), Length::from_value(2.0), Length::from_value(3.0),
				roty_quat(2.5) * rotx_quat(1.2)
			);

		const auto cmcRelationRecoveredRoundTrip =
			SpaceRelation::GetStaticRelation(arbitraryPose).OffsetBy(cmcRelationRecovered).RelativeTo(SpaceRelation::GetStaticRelation(arbitraryPose));

		if (cmcRelationRecoveredRoundTrip.GetPose())
			cout << "rr " << to_string(*cmcRelationRecoveredRoundTrip.GetPose()) << endl;
		else
			cout << "rr No Relation" << endl;

		/*
			Leap shifts all the thumb bones so that Leap's "Metacarpal" is a fake bone
			between the Carpus and the real Metacarpal.
		*/
		Translate(skeleton, handedness, leap.bone(Leap::Bone::TYPE_PROXIMAL), unicorn.Metacarpal);
		Translate(skeleton, handedness, leap.bone(Leap::Bone::TYPE_INTERMEDIATE), unicorn.ProximalPhalanx);
		Translate(skeleton, handedness, leap.bone(Leap::Bone::TYPE_DISTAL), unicorn.DistalPhalanx);
	}

	void Translate(Skeleton &skeleton, Handedness handedness, Arm &arm, const Leap::Finger &leap, Finger &unicorn)
	{
		const auto skeletonSpace = skeleton.GetSpace();
		const auto handOrientation = *arm.Wrist.GetSpace().RelativeTo(skeletonSpace).Orientation;

		const auto &leapMetacarpal = leap.bone(Leap::Bone::TYPE_METACARPAL);
		const auto cmcJointPosition = ToXrPosition(leapMetacarpal.prevJoint());

		const auto cmcRelation =
			SpaceRelation::GetDynamicRelation(Pose(cmcJointPosition, handOrientation));

		unicorn.Cmc.GetSpaceOrigin()->Update(skeletonSpace, cmcRelation);
		Translate(skeleton, handedness, leapMetacarpal, unicorn.Metacarpal);
		Translate(skeleton, handedness, leap.bone(Leap::Bone::TYPE_PROXIMAL), unicorn.ProximalPhalanx);
		Translate(skeleton, handedness, leap.bone(Leap::Bone::TYPE_INTERMEDIATE), unicorn.IntermediatePhalanx);
		Translate(skeleton, handedness, leap.bone(Leap::Bone::TYPE_DISTAL), unicorn.DistalPhalanx);
	}

	void Translate(Skeleton &skeleton, Handedness handedness, const Leap::Arm &leap, Arm &unicorn)
	{
		const double TauDiv4 = acos(0.0);

		const auto skeletonSpace = skeleton.GetSpace();
		const quat<double> orientation =
			FromBasisToBoostQvm(leap.basis(), handedness) *
			rotx_quat(-TauDiv4);

		const auto centerPosition = ToXrPosition(leap.center());
		const auto elbowPosition = ToXrPosition(leap.elbowPosition());
		const auto wristPosition = ToXrPosition(leap.wristPosition());

		const auto centerRelation = SpaceRelation::GetDynamicRelation(Pose(centerPosition, orientation));
		const auto elbowRelation = SpaceRelation::GetDynamicRelation(Pose(elbowPosition, orientation));
		const auto wristRelation = SpaceRelation::GetDynamicRelation(Pose(wristPosition, orientation));

		unicorn.Elbow.GetSpaceOrigin()->Update(skeletonSpace, elbowRelation);
		unicorn.Forearm.GetMidpointSpaceOrigin()->Update(skeletonSpace, centerRelation);
		unicorn.Wrist.GetSpaceOrigin()->Update(skeletonSpace, wristRelation);
		// TODO: direction, width?
	}

	void Translate(Skeleton &skeleton, Handedness handedness, const Leap::Hand &leap, Arm &unicorn)
	{
		const quat<double> orientation =
			FromBasisToBoostQvm(leap.basis(), handedness);

		const auto palmPosition = ToXrPosition(leap.palmPosition());
		const auto palmVelocity = ToXrVelocity(leap.palmVelocity());

		const auto palmRelation =
			SpaceRelation::GetDynamicRelation
			(
				Pose(palmPosition, orientation),
				palmVelocity
			);

		unicorn.Hand.Palm.Center.GetSpaceOrigin()->Update(skeleton.GetSpace(), palmRelation);

		Translate(skeleton, handedness, leap.arm(), unicorn);

		// TODO: hand.grab* ?
		// TODO: hand.isValid
		// TODO: hand.palmNormal
		// TODO: hand.palmWidth
		// TODO: hand.pinch* ?
		// TODO: hand.sphere*

		const auto &fingers = leap.fingers();
		Translate(skeleton, handedness, unicorn, fingers[0], unicorn.Hand.Thumb);
		Translate(skeleton, handedness, unicorn, fingers[1], unicorn.Hand.FirstFinger);
		Translate(skeleton, handedness, unicorn, fingers[2], unicorn.Hand.SecondFinger);
		Translate(skeleton, handedness, unicorn, fingers[3], unicorn.Hand.ThirdFinger);
		Translate(skeleton, handedness, unicorn, fingers[4], unicorn.Hand.ForthFinger);
	}

	void Clear(Joint &joint)
	{
		joint.GetSpaceOrigin()->UpdateNull();
	}

	void Clear(EndSite &endSite)
	{
		endSite.GetSpaceOrigin()->UpdateNull();
	}

	void Clear(Bone &bone)
	{
		bone.GetMidpointSpaceOrigin()->UpdateNull();
	}

	void Clear(HandSurface &handSurface)
	{
		Clear(handSurface.Center);
	}

	void Clear(Thumb &thumb)
	{
		Clear(thumb.Cmc);
		Clear(thumb.Metacarpal);
		Clear(thumb.Mcp);
		Clear(thumb.ProximalPhalanx);
		Clear(thumb.Ip);
		Clear(thumb.DistalPhalanx);
		Clear(thumb.Tip);
	}

	void Clear(Finger &finger)
	{
		Clear(finger.Cmc);
		Clear(finger.Metacarpal);
		Clear(finger.Mcp);
		Clear(finger.ProximalPhalanx);
		Clear(finger.Pip);
		Clear(finger.IntermediatePhalanx);
		Clear(finger.Dip);
		Clear(finger.DistalPhalanx);
		Clear(finger.Tip);
	}

	void Clear(Hand &hand)
	{
		Clear(hand.Carpus);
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
		Clear(arm.Forearm);
		Clear(arm.Wrist);
		Clear(arm.Hand);
	}

	void Translate(const Leap::Frame &leap, Skeleton &unicorn)
	{
		const float minConfidence = nextafter(0.0f, 1.0f);

		//cout << "Hand Count: " << frame.hands().count() << endl;

		float leftConfidence = 0.0;
		float rightConfidence = 0.0;

		for (const auto &hand : leap.hands())
		{
			const auto confidence = hand.confidence();

			if (hand.isLeft())
			{
				if (leftConfidence < confidence)
				{
					leftConfidence = confidence;
					Translate(unicorn, Handedness::LeftHanded, hand, unicorn.LeftArm);
				}
			}
			else if (hand.isRight())
			{
				if (rightConfidence < confidence)
				{
					rightConfidence = confidence;
					Translate(unicorn, Handedness::RightHanded, hand, unicorn.RightArm);
				}
			}
		}

		if (leftConfidence <= minConfidence)
			Clear(unicorn.LeftArm);
		if (rightConfidence <= minConfidence)
			Clear(unicorn.RightArm);
	}
}

void LeapMotionV2::Update()
{
	if (!mConnected)
		return;

	const Leap::Frame &frame = mImpl->Controller.frame();
	const auto frameId = frame.id();

	if (frameId >= mImpl->NextFrameId)
	{
		mImpl->NextFrameId =
			(frameId == numeric_limits<decltype(mImpl->NextFrameId)>::max()) ?
				numeric_limits<decltype(mImpl->NextFrameId)>::lowest() :
				frameId + 1;

		Translate(frame, mSkeleton);
	}
}
