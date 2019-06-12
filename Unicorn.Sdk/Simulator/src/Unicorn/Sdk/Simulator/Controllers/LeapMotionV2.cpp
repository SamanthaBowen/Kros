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
	return mSkeleton.SetCurrentSpace(space);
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
	void Translate(Skeleton &skeleton, const Leap::Bone &leap, Bone &unicorn)
	{
		const double TauDiv4 = acos(0.0);

		const auto skeletonSpace = skeleton.GetSpace();
		Ogre::Matrix4 basisO = ToOgre(leap.basis());
		const quat<double> orientation =
			//rotx_quat(-TauDiv4) *
			inverse(ToBoostQvmNormalized(basisO.extractQuaternion()));

		const auto centerPosition = ToXrPosition(leap.center());
		// TODO: const auto length = FromLeapToXrLength(leap.length());
		// TODO: leap.direction, leap.isValid, leap.width

		const auto nextSitePosition = ToXrPosition(leap.nextJoint());

		unicorn.SetMidpointCurrentSpace(skeletonSpace.OffsetBy(Pose(centerPosition, orientation)));
		unicorn.GetTailSite()->SetCurrentSpace(skeletonSpace.OffsetBy(Pose(nextSitePosition, orientation)));
	}

	void Translate(Skeleton &skeleton, Arm &arm, const Leap::Finger &leap, Thumb &unicorn)
	{
		const auto skeletonSpace = skeleton.GetSpace();
		const auto handOrientation = arm.Wrist.GetSpace().RelativeTo(skeletonSpace)->Orientation;

		const auto &leapPsuedoMetacarpal = leap.bone(Leap::Bone::TYPE_METACARPAL);
		const auto cmcJointPosition = ToXrPosition(leapPsuedoMetacarpal.prevJoint());

		unicorn.Cmc.SetCurrentSpace(skeletonSpace.OffsetBy(Pose(cmcJointPosition, handOrientation)));

		/*
			Leap shifts all the thumb bones so that Leap's "Metacarpal" is a fake bone
			between the Carpus and the real Metacarpal.
		*/
		Translate(skeleton, leap.bone(Leap::Bone::TYPE_PROXIMAL), unicorn.Metacarpal);
		Translate(skeleton, leap.bone(Leap::Bone::TYPE_INTERMEDIATE), unicorn.ProximalPhalanx);
		Translate(skeleton, leap.bone(Leap::Bone::TYPE_DISTAL), unicorn.DistalPhalanx);
	}

	void Translate(Skeleton &skeleton, Arm &arm, const Leap::Finger &leap, Finger &unicorn)
	{
		const auto skeletonSpace = skeleton.GetSpace();
		const auto handOrientation = arm.Wrist.GetSpace().RelativeTo(skeletonSpace)->Orientation;

		const auto &leapMetacarpal = leap.bone(Leap::Bone::TYPE_METACARPAL);
		const auto cmcJointPosition = ToXrPosition(leapMetacarpal.prevJoint());

		unicorn.Cmc.SetCurrentSpace(skeletonSpace.OffsetBy(Pose(cmcJointPosition, handOrientation)));
		Translate(skeleton, leapMetacarpal, unicorn.Metacarpal);
		Translate(skeleton, leap.bone(Leap::Bone::TYPE_PROXIMAL), unicorn.ProximalPhalanx);
		Translate(skeleton, leap.bone(Leap::Bone::TYPE_INTERMEDIATE), unicorn.IntermediatePhalanx);
		Translate(skeleton, leap.bone(Leap::Bone::TYPE_DISTAL), unicorn.DistalPhalanx);
	}

	void Translate(Skeleton &skeleton, const Leap::Arm &leap, Arm &unicorn)
	{
		const double TauDiv4 = acos(0.0);

		const auto skeletonSpace = skeleton.GetSpace();
		Ogre::Matrix4 basisO = ToOgre(leap.basis());
		const quat<double> orientation =
			//rotx_quat(-TauDiv4) *
			inverse(ToBoostQvmNormalized(basisO.extractQuaternion()));

		const auto centerPosition = ToXrPosition(leap.center());
		const auto elbowPosition = ToXrPosition(leap.elbowPosition());
		const auto wristPosition = ToXrPosition(leap.wristPosition());

		unicorn.Elbow.SetCurrentSpace(skeletonSpace.OffsetBy(Pose(elbowPosition, orientation)));
		unicorn.Forearm.SetMidpointCurrentSpace(skeletonSpace.OffsetBy(Pose(centerPosition, orientation)));
		unicorn.Wrist.SetCurrentSpace(skeletonSpace.OffsetBy(Pose(wristPosition, orientation)));
		// TODO: direction, width?
	}

	void Translate(Skeleton &skeleton, Handedness handedness, const Leap::Hand &leap, Arm &unicorn)
	{
		auto basisL = leap.basis();

		if (handedness == Handedness::LeftHanded)
		{
			basisL.xBasis = -basisL.xBasis;
			basisL.yBasis.x = -basisL.yBasis.x;
			basisL.zBasis.x = -basisL.zBasis.x;
			basisL.origin.x = -basisL.origin.x;
		}

		Ogre::Matrix4 basisO = ToOgre(basisL);

		const quat<double> orientation = inverse(ToBoostQvmNormalized(basisO.extractQuaternion()));

		const auto palmPosition = ToXrPosition(leap.palmPosition());

		Translate(skeleton, leap.arm(), unicorn);
		unicorn.Hand.Palm.Center.SetCurrentSpace(skeleton.GetSpace().OffsetBy(Pose(palmPosition, orientation)));

		// TODO: hand.grab* ?
		// TODO: hand.isValid
		// TODO: hand.palmNormal
		// TODO: hand.palmWidth
		// TODO: hand.pinch* ?
		// TODO: hand.sphere*

		const auto &fingers = leap.fingers();
		Translate(skeleton, unicorn, fingers[0], unicorn.Hand.Thumb);
		Translate(skeleton, unicorn, fingers[1], unicorn.Hand.FirstFinger);
		Translate(skeleton, unicorn, fingers[2], unicorn.Hand.SecondFinger);
		Translate(skeleton, unicorn, fingers[3], unicorn.Hand.ThirdFinger);
		Translate(skeleton, unicorn, fingers[4], unicorn.Hand.ForthFinger);
	}

	void Translate(const Leap::Frame &leap, Skeleton &unicorn)
	{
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

			//cout << "\t" << "Hand" << endl;
		}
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
