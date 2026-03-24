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

#include "LeapMotionV2.hpp"

#include "Utils.hpp"

using namespace std;
using namespace boost::qvm;
using namespace Kros::InternalTools::RemoteSkeleton;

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
	mController.setPolicy(Leap::Controller::PolicyFlag::POLICY_OPTIMIZE_HMD);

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

	void Translate(Handedness handedness, Arm &arm, const Leap::Finger &leap, Thumb &kros)
	{
		const auto handOrientation = arm.Wrist.Orientation;

		const auto &leapPsuedoMetacarpal = leap.bone(Leap::Bone::TYPE_METACARPAL);
		const auto cmcJointPosition = ToXrPosition(leapPsuedoMetacarpal.prevJoint());

		kros.Cmc = Pose(cmcJointPosition, handOrientation);

		/*
			Leap shifts all the thumb bones so that Leap's "Metacarpal" is a fake bone
			between the Carpus and the real Metacarpal.
		*/
		Translate(handedness, leap.bone(Leap::Bone::TYPE_PROXIMAL), kros.Mcp);
		Translate(handedness, leap.bone(Leap::Bone::TYPE_INTERMEDIATE), kros.Ip);
		Translate(handedness, leap.bone(Leap::Bone::TYPE_DISTAL), kros.Tip);
	}

	void Translate(Handedness handedness, Arm &arm, const Leap::Finger &leap, Finger &kros)
	{
		const auto handOrientation = arm.Wrist.Orientation;

		const auto &leapMetacarpal = leap.bone(Leap::Bone::TYPE_METACARPAL);
		const auto cmcJointPosition = ToXrPosition(leapMetacarpal.prevJoint());

		kros.Cmc = Pose(cmcJointPosition, handOrientation);
		Translate(handedness, leapMetacarpal, kros.Mcp);
		Translate(handedness, leap.bone(Leap::Bone::TYPE_PROXIMAL), kros.Pip);
		Translate(handedness, leap.bone(Leap::Bone::TYPE_INTERMEDIATE), kros.Dip);
		Translate(handedness, leap.bone(Leap::Bone::TYPE_DISTAL), kros.Tip);
	}

	void Translate(Handedness handedness, const Leap::Arm &leap, Arm &kros)
	{
		const double TauDiv4 = acos(0.0);

		const quat<double> orientation =
			FromBasisToBoostQvm(leap.basis(), handedness) *
			rotx_quat(-TauDiv4);

		const auto elbowPosition = ToXrPosition(leap.elbowPosition());
		const auto wristPosition = ToXrPosition(leap.wristPosition());

		kros.Elbow = Pose(elbowPosition, orientation);
		kros.Wrist = Pose(wristPosition, orientation);
	}

	void Translate(Handedness handedness, const Leap::Hand &leap, Arm &kros)
	{
		kros.IsValid = true;

		const quat<double> orientation =
			FromBasisToBoostQvm(leap.basis(), handedness);

		const auto palmPosition = ToXrPosition(leap.palmPosition());

		kros.Hand_.Palm = Pose(palmPosition, orientation);

		Translate(handedness, leap.arm(), kros);

		const auto &fingers = leap.fingers();
		Translate(handedness, kros, fingers[0], kros.Hand_.Thumb_);
		Translate(handedness, kros, fingers[1], kros.Hand_.FirstFinger);
		Translate(handedness, kros, fingers[2], kros.Hand_.SecondFinger);
		Translate(handedness, kros, fingers[3], kros.Hand_.ThirdFinger);
		Translate(handedness, kros, fingers[4], kros.Hand_.ForthFinger);
	}

	void Translate(const Leap::Frame &leap, Frame &kros)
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
					Translate(Handedness::LeftHanded, hand, kros.LeftArm);
				}
			}
			else if (hand.isRight())
			{
				if (rightConfidence < confidence)
				{
					rightConfidence = confidence;
					Translate(Handedness::RightHanded, hand, kros.RightArm);
				}
			}
		}

		if (leftConfidence <= minConfidence)
			kros.LeftArm.IsValid = false;
		if (rightConfidence <= minConfidence)
			kros.RightArm.IsValid = false;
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
