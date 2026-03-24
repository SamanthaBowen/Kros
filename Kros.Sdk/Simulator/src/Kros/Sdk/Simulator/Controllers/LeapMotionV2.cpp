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

#ifdef WITH_LEAPV2

#include "LeapMotionV2.hpp"

#include <Kros/Utils/Math/Constants.hpp>
#include <Leap.h>
#include "detail/LeapV2Convert.hpp"

using namespace std;
using namespace boost::qvm;
using namespace Kros::Utils::Math;

using namespace Kros::XrUi;
using namespace Kros::XrUi::detail;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Input;
using namespace Kros::XrUi::Input::Skeletons;

using namespace Kros::Sdk::Simulator::Controllers;
using namespace Kros::Sdk::Simulator::Controllers::detail;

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
	void Translate(Skeleton &skeleton, Handedness handedness, const Leap::Bone &leap, Bone &kros)
	{
		const auto skeletonSpace = skeleton.GetSpace();
		const quat<double> orientation = FromBasisToBoostQvm(leap.basis(), handedness) * rotx_quat(-quarter_tau);

		const auto centerPosition = ToXrPosition(leap.center());
		// TODO: const auto length = FromLeapToXrLength(leap.length());
		// TODO: leap.direction, leap.isValid, leap.width
		// TODO: if !leap.isValid, then space relations should not exist.

		const auto nextSitePosition = ToXrPosition(leap.nextJoint());

		const auto midpointRelation =
			SpaceRelation::GetDynamicRelation(Pose(centerPosition, orientation));

		const auto nextSiteRelation =
			SpaceRelation::GetDynamicRelation(Pose(nextSitePosition, orientation));

		kros.GetMidpointSpaceOrigin()->Update(skeletonSpace, midpointRelation);
		kros.GetTail()->GetSpaceOrigin()->Update(skeletonSpace, nextSiteRelation);
	}

	void Translate(Skeleton &skeleton, Handedness handedness, Arm &arm, const Leap::Finger &leap, Thumb &kros)
	{
		const auto skeletonSpace = skeleton.GetSpace();
		const auto handOrientation = *arm.Wrist.GetSpace().RelativeTo(skeletonSpace).Orientation;

		const auto &leapPsuedoMetacarpal = leap.bone(Leap::Bone::TYPE_METACARPAL);
		const auto cmcJointPosition = ToXrPosition(leapPsuedoMetacarpal.prevJoint());

		const auto cmcRelation =
			SpaceRelation::GetDynamicRelation(Pose(cmcJointPosition, handOrientation));

		kros.Cmc.GetSpaceOrigin()->Update(skeletonSpace, cmcRelation);

		/*
			Leap shifts all the thumb bones so that Leap's "Metacarpal" is a fake bone
			between the Carpus and the real Metacarpal.
		*/
		Translate(skeleton, handedness, leap.bone(Leap::Bone::TYPE_PROXIMAL), kros.Metacarpal);
		Translate(skeleton, handedness, leap.bone(Leap::Bone::TYPE_INTERMEDIATE), kros.ProximalPhalanx);
		Translate(skeleton, handedness, leap.bone(Leap::Bone::TYPE_DISTAL), kros.DistalPhalanx);
	}

	void Translate(Skeleton &skeleton, Handedness handedness, Arm &arm, const Leap::Finger &leap, Finger &kros)
	{
		const auto skeletonSpace = skeleton.GetSpace();
		const auto handOrientation = *arm.Wrist.GetSpace().RelativeTo(skeletonSpace).Orientation;

		const auto &leapMetacarpal = leap.bone(Leap::Bone::TYPE_METACARPAL);
		const auto cmcJointPosition = ToXrPosition(leapMetacarpal.prevJoint());

		const auto cmcRelation =
			SpaceRelation::GetDynamicRelation(Pose(cmcJointPosition, handOrientation));

		kros.Cmc.GetSpaceOrigin()->Update(skeletonSpace, cmcRelation);
		Translate(skeleton, handedness, leapMetacarpal, kros.Metacarpal);
		Translate(skeleton, handedness, leap.bone(Leap::Bone::TYPE_PROXIMAL), kros.ProximalPhalanx);
		Translate(skeleton, handedness, leap.bone(Leap::Bone::TYPE_INTERMEDIATE), kros.IntermediatePhalanx);
		Translate(skeleton, handedness, leap.bone(Leap::Bone::TYPE_DISTAL), kros.DistalPhalanx);
	}

	void Translate(Skeleton &skeleton, Handedness handedness, const Leap::Arm &leap, Arm &kros)
	{
		const auto skeletonSpace = skeleton.GetSpace();
		const quat<double> orientation =
			FromBasisToBoostQvm(leap.basis(), handedness) *
			rotx_quat(-quarter_tau);

		const auto centerPosition = ToXrPosition(leap.center());
		const auto elbowPosition = ToXrPosition(leap.elbowPosition());
		const auto wristPosition = ToXrPosition(leap.wristPosition());

		const auto centerRelation = SpaceRelation::GetDynamicRelation(Pose(centerPosition, orientation));
		const auto elbowRelation = SpaceRelation::GetDynamicRelation(Pose(elbowPosition, orientation));
		const auto wristRelation = SpaceRelation::GetDynamicRelation(Pose(wristPosition, orientation));

		kros.Elbow.GetSpaceOrigin()->Update(skeletonSpace, elbowRelation);
		kros.Forearm.GetMidpointSpaceOrigin()->Update(skeletonSpace, centerRelation);
		kros.Wrist.GetSpaceOrigin()->Update(skeletonSpace, wristRelation);
		// TODO: direction, width?
	}

	void Translate(Skeleton &skeleton, Handedness handedness, const Leap::Hand &leap, Arm &kros)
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

		kros.Hand.Palm.Center.GetSpaceOrigin()->Update(skeleton.GetSpace(), palmRelation);

		Translate(skeleton, handedness, leap.arm(), kros);

		// TODO: hand.grab* ?
		// TODO: hand.isValid
		// TODO: hand.palmNormal
		// TODO: hand.palmWidth
		// TODO: hand.pinch* ?
		// TODO: hand.sphere*

		const auto &fingers = leap.fingers();
		Translate(skeleton, handedness, kros, fingers[0], kros.Hand.Thumb);
		Translate(skeleton, handedness, kros, fingers[1], kros.Hand.FirstFinger);
		Translate(skeleton, handedness, kros, fingers[2], kros.Hand.SecondFinger);
		Translate(skeleton, handedness, kros, fingers[3], kros.Hand.ThirdFinger);
		Translate(skeleton, handedness, kros, fingers[4], kros.Hand.ForthFinger);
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

	void Translate(const Leap::Frame &leap, Skeleton &kros)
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
					Translate(kros, Handedness::LeftHanded, hand, kros.LeftArm);
				}
			}
			else if (hand.isRight())
			{
				if (rightConfidence < confidence)
				{
					rightConfidence = confidence;
					Translate(kros, Handedness::RightHanded, hand, kros.RightArm);
				}
			}
		}

		if (leftConfidence <= minConfidence)
			Clear(kros.LeftArm);
		if (rightConfidence <= minConfidence)
			Clear(kros.RightArm);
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

		Translate(frame, GetSkeletonImpl());
	}
}

#endif // #ifdef WITH_LEAPV2
