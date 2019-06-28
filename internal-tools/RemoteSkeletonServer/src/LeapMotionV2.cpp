#include "LeapMotionV2.hpp"

#include "Utils.hpp"

using namespace std;
using namespace boost::qvm;
using namespace Unicorn::Utils::Math;
using namespace Unicorn::InternalTools::RemoteSkeleton;

LeapMotionV2::LeapMotionV2() :
	mNextFrameId(0),
	mConnected(false)
{
	mController.addListener(*this);
}

LeapMotionV2::~LeapMotionV2()
{
	mController.removeListener(*this);
}

void LeapMotionV2::onConnect(const Leap::Controller &controller)
{
	//mController.setPolicy(Leap::Controller::PolicyFlag::POLICY_BACKGROUND_FRAMES);
	//mController.setPolicy(Leap::Controller::PolicyFlag::POLICY_OPTIMIZE_HMD);

	mConnected = true;
}

void LeapMotionV2::onDisconnect(const Leap::Controller &controller)
{
	mConnected = false;
}

void LeapMotionV2::onFrame(const Leap::Controller &controller)
{
}

namespace
{
	void Translate(Handedness handedness, const Leap::Bone &leap, Pose &nextJoint)
	{
		const double TauDiv4 = acos(0.0);

		const quat<double> orientation = FromBasisToBoostQvm(leap.basis(), handedness) * rotx_quat(-TauDiv4);

		const auto nextSitePosition = ToXrPosition(leap.nextJoint());

		nextJoint = Pose(nextSitePosition, orientation);
	}

	void Translate(Handedness handedness, Arm &arm, const Leap::Finger &leap, Thumb &unicorn)
	{
		const auto handOrientation = arm.Wrist.Orientation;

		const auto &leapPsuedoMetacarpal = leap.bone(Leap::Bone::TYPE_METACARPAL);
		const auto cmcJointPosition = ToXrPosition(leapPsuedoMetacarpal.prevJoint());

		unicorn.Cmc = Pose(cmcJointPosition, handOrientation);

		/*
			Leap shifts all the thumb bones so that Leap's "Metacarpal" is a fake bone
			between the Carpus and the real Metacarpal.
		*/
		Translate(handedness, leap.bone(Leap::Bone::TYPE_PROXIMAL), unicorn.Mcp);
		Translate(handedness, leap.bone(Leap::Bone::TYPE_INTERMEDIATE), unicorn.Ip);
		Translate(handedness, leap.bone(Leap::Bone::TYPE_DISTAL), unicorn.Tip);
	}

	void Translate(Handedness handedness, Arm &arm, const Leap::Finger &leap, Finger &unicorn)
	{
		const auto handOrientation = arm.Wrist.Orientation;

		const auto &leapMetacarpal = leap.bone(Leap::Bone::TYPE_METACARPAL);
		const auto cmcJointPosition = ToXrPosition(leapMetacarpal.prevJoint());

		unicorn.Cmc = Pose(cmcJointPosition, handOrientation);
		Translate(handedness, leapMetacarpal, unicorn.Mcp);
		Translate(handedness, leap.bone(Leap::Bone::TYPE_PROXIMAL), unicorn.Pip);
		Translate(handedness, leap.bone(Leap::Bone::TYPE_INTERMEDIATE), unicorn.Dip);
		Translate(handedness, leap.bone(Leap::Bone::TYPE_DISTAL), unicorn.Tip);
	}

	void Translate(Handedness handedness, const Leap::Arm &leap, Arm &unicorn)
	{
		const double TauDiv4 = acos(0.0);

		const quat<double> orientation =
			FromBasisToBoostQvm(leap.basis(), handedness) *
			rotx_quat(-TauDiv4);

		const auto elbowPosition = ToXrPosition(leap.elbowPosition());
		const auto wristPosition = ToXrPosition(leap.wristPosition());

		unicorn.Elbow = Pose(elbowPosition, orientation);
		unicorn.Wrist = Pose(wristPosition, orientation);
	}

	void Translate(Handedness handedness, const Leap::Hand &leap, Arm &unicorn)
	{
		unicorn.IsValid = true;

		const quat<double> orientation =
			FromBasisToBoostQvm(leap.basis(), handedness);

		const auto palmPosition = ToXrPosition(leap.palmPosition());

		unicorn.Hand_.Palm = Pose(palmPosition, orientation);

		Translate(handedness, leap.arm(), unicorn);

		const auto &fingers = leap.fingers();
		Translate(handedness, unicorn, fingers[0], unicorn.Hand_.Thumb_);
		Translate(handedness, unicorn, fingers[1], unicorn.Hand_.FirstFinger);
		Translate(handedness, unicorn, fingers[2], unicorn.Hand_.SecondFinger);
		Translate(handedness, unicorn, fingers[3], unicorn.Hand_.ThirdFinger);
		Translate(handedness, unicorn, fingers[4], unicorn.Hand_.ForthFinger);
	}

	void Translate(const Leap::Frame &leap, Frame &unicorn)
	{
		const float minConfidence = nextafter(0.0f, 1.0f);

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
					Translate(Handedness::LeftHanded, hand, unicorn.LeftArm);
				}
			}
			else if (hand.isRight())
			{
				if (rightConfidence < confidence)
				{
					rightConfidence = confidence;
					Translate(Handedness::RightHanded, hand, unicorn.RightArm);
				}
			}
		}

		if (leftConfidence <= minConfidence)
			unicorn.LeftArm.IsValid = false;
		if (rightConfidence <= minConfidence)
			unicorn.RightArm.IsValid = false;
	}
}

void LeapMotionV2::Update(Frame &frame)
{
	if (!mConnected)
		return;

	const Leap::Frame &frameLeap = mController.frame();
	const auto frameId = frameLeap.id();

	if (frameId >= mNextFrameId)
	{
		mNextFrameId =
			(frameId == numeric_limits<decltype(mNextFrameId)>::max()) ?
				numeric_limits<decltype(mNextFrameId)>::lowest() :
				frameId + 1;

		Translate(frameLeap, frame);
	}
}
