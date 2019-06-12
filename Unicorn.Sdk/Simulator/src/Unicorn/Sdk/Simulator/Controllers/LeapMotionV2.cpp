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

	Impl(LeapMotionV2 *this_);

	virtual void onConnect(const Leap::Controller &controller) override final;
	virtual void onFrame(const Leap::Controller &controller) override final;
};

LeapMotionV2::Impl::Impl(LeapMotionV2 *this_) :
	this_(this_)
{
}

void LeapMotionV2::Impl::onConnect(const Leap::Controller &controller)
{
	if (&Controller == &controller)
		this_->HandleConnected();
}

void LeapMotionV2::Impl::onFrame(const Leap::Controller &controller)
{
	if (&Controller == &controller)
		this_->HandleFrame();
}

LeapMotionV2::LeapMotionV2() :
	mImpl(make_unique<Impl>(this))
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
}

namespace
{
	void Translate(Skeleton &skeleton, Handedness handedness, const Leap::Hand &leap, Arm &unicorn)
	{
		Ogre::Matrix4 basisO = ToOgre(leap.basis());

		// TODO: Might be flipped wrong based on handedness.
		const quat<double> orientation = ToBoostQvmNormalized(basisO.extractQuaternion());

		const auto wristPosition = ToXrPosition(leap.wristPosition());
		const auto palmPosition = ToXrPosition(leap.palmPosition());

		unicorn.Wrist.SetCurrentSpace(skeleton.GetSpace().OffsetBy(Pose(wristPosition, orientation)));
		unicorn.Hand.Palm.SetCurrentSpace(skeleton.GetSpace().OffsetBy(Pose(palmPosition, orientation)));

		if (const auto relation = unicorn.Wrist.GetSpace().RelativeTo(skeleton.GetSpace()))
			cout << "\t" << to_string(*relation) << endl;
		else
			cout << "\t" << "nullopt" << endl;

		// TODO: hand.arm
		// TODO: hand.fingers
		// TODO: hand.grab* ?
		// TODO: hand.isValid
		// TODO: hand.palmNormal
		// TODO: hand.palmWidth
		// TODO: hand.pinch* ?
		// TODO: hand.sphere*
	}
}

void LeapMotionV2::HandleFrame()
{
	const Leap::Frame &frame = mImpl->Controller.frame();

	//cout << "Hand Count: " << frame.hands().count() << endl;

	float leftConfidence = 0.0;
	float rightConfidence = 0.0;

	for (const auto &hand : frame.hands())
	{
		const auto confidence = hand.confidence();

		if (hand.isLeft())
		{
			if (leftConfidence < confidence)
			{
				leftConfidence = confidence;
				Translate(mSkeleton, Handedness::LeftHanded, hand, mSkeleton.LeftArm);
			}
		}
		else if (hand.isRight())
		{
			if (rightConfidence < confidence)
			{
				rightConfidence = confidence;
				Translate(mSkeleton, Handedness::RightHanded, hand, mSkeleton.RightArm);
			}
		}

		//cout << "\t" << "Hand" << endl;
	}
}
