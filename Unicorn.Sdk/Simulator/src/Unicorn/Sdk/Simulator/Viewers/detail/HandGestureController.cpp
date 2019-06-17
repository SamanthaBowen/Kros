#include "HandGestureController.hpp"

#include <Unicorn/Xr/Gestures/Pointing.hpp>
#include <Unicorn/Xr/Gestures/Touch.hpp>
#include <Unicorn/Xr/Gestures/Grab.hpp>
#include <Unicorn/Xr/Gestures/Push.hpp>
#include <Unicorn/Xr/Reference/Metric.hpp>

using namespace std;
using namespace boost::qvm;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Gestures;
using namespace Unicorn::Xr::Input::Skeletons;
using namespace Unicorn::Xr::Reference;

using namespace Unicorn::Sdk::Simulator::Viewers::detail;

namespace
{
	shared_ptr<AbsoluteTouch> &Make(shared_ptr<AbsoluteTouch> &gesture, Viewer *viewer)
	{
		if (!gesture)
			gesture = make_shared<AbsoluteTouch>(viewer);

		return gesture;
	}

	shared_ptr<AbsolutePush> &Make(shared_ptr<AbsolutePush> &gesture, Viewer *viewer)
	{
		if (!gesture)
			gesture = make_shared<AbsolutePush>(viewer);

		return gesture;
	}

	shared_ptr<AbsolutePointing> &Make(shared_ptr<AbsolutePointing> &gesture, Viewer *viewer)
	{
		if (!gesture)
			gesture = make_shared<AbsolutePointing>(viewer);

		return gesture;
	}

	shared_ptr<AbsoluteGrab> &Make(shared_ptr<AbsoluteGrab> &gesture, Viewer *viewer, const Sphere &sphere, const quat<double> &orientation)
	{
		if (gesture)
		{
			gesture->SetSphere(sphere);
			gesture->SetOrientation(orientation);
		}
		else
			gesture = make_shared<AbsoluteGrab>(viewer, sphere, orientation);

		return gesture;
	}

	void Unmake(shared_ptr<AbsoluteTouch> &gesture)
	{
		if (gesture)
			exchange(gesture, nullptr)->Unmake();
	}

	void Unmake(shared_ptr<AbsolutePush> &gesture)
	{
		if (gesture)
			exchange(gesture, nullptr)->Unmake();
	}

	void Unmake(shared_ptr<AbsolutePointing> &gesture)
	{
		if (gesture)
			exchange(gesture, nullptr)->Unmake();
	}

	void Unmake(shared_ptr<AbsoluteGrab> &gesture)
	{
		if (gesture)
			exchange(gesture, nullptr)->Unmake();
	}
}

HandGestureController::DigitGestures::~DigitGestures()
{
	Unmake(Touch);
	Unmake(Push);
}

HandGestureController::HandGestures::~HandGestures()
{
	Unmake(IndexPointing);
	Unmake(Pinch);
	Unmake(Grab);
}

HandGestureController::HandGestureController(Viewer *viewer, const Skeleton *skeleton) :
	mViewer(viewer),
	mSkeleton(skeleton)
{
}

void HandGestureController::InjectInto(Xr::Root *root)
{
	InjectInto(root, mSkeleton->LeftArm.Hand, mLeftHand);
	InjectInto(root, mSkeleton->RightArm.Hand, mRightHand);
}

void HandGestureController::InjectInto(Root *root, const Hand &hand, HandGestures &gestures)
{
	// TODO: Don't crash if skeleton space is independent of root space.

	const auto rootSpace = root->GetSpace();
	const auto indexTipPos = hand.FirstFinger.Tip.GetSpace().RelativeTo(rootSpace)->Position;
	const auto indexDipPos = hand.FirstFinger.Dip.GetSpace().RelativeTo(rootSpace)->Position;
	const auto indexPipPos = hand.FirstFinger.Pip.GetSpace().RelativeTo(rootSpace)->Position;
	const auto indexMcpPos = hand.FirstFinger.Mcp.GetSpace().RelativeTo(rootSpace)->Position;
	const auto indexCmcPos = hand.FirstFinger.Cmc.GetSpace().RelativeTo(rootSpace)->Position;

	const auto indexDistalDir = normalized(indexTipPos - indexDipPos);
	const auto indexIntermediateDir = normalized(indexDipPos - indexPipPos);
	const auto indexProximalDir = normalized(indexPipPos - indexMcpPos);
	const auto indexMetacarpalDir = normalized(indexMcpPos - indexCmcPos);

	// TODO: Protected against division by 0.

	// Index finger pointing requires a mostly straight index finger.
	if
	(
		(dot(indexDistalDir, indexIntermediateDir) > 0.0) and
		(dot(indexIntermediateDir, indexProximalDir) > 0.0) and
		(dot(indexProximalDir, indexMetacarpalDir) > 0.0)
	)
	{
		const auto indexOveralDir = normalized(indexTipPos - indexMcpPos);
		const auto middleDistalDir =
			normalized
			(
				hand.SecondFinger.Tip.GetSpace().RelativeTo(rootSpace)->Position -
				hand.SecondFinger.Dip.GetSpace().RelativeTo(rootSpace)->Position
			);
		const auto ringDistalDir =
			normalized
			(
				hand.ThirdFinger.Tip.GetSpace().RelativeTo(rootSpace)->Position -
				hand.ThirdFinger.Dip.GetSpace().RelativeTo(rootSpace)->Position
			);
		const auto pinkyDistalDir =
			normalized
			(
				hand.ForthFinger.Tip.GetSpace().RelativeTo(rootSpace)->Position -
				hand.ForthFinger.Dip.GetSpace().RelativeTo(rootSpace)->Position
			);

		// Index finger pointing requires the other fingers be pointing away.
		if
		(
			(dot(indexOveralDir, middleDistalDir) < 0.0) and
			(dot(indexOveralDir, ringDistalDir) < 0.0) and
			(dot(indexOveralDir, pinkyDistalDir) < 0.0)
		)
		{
			const auto &indexPointing = Make(gestures.IndexPointing, mViewer);

			indexPointing->SetRay(Ray(indexTipPos, indexOveralDir));
			root->InjectGesture(indexPointing);
		}
	}

	// TODO: Pinch, Grab

	InjectInto(root, hand.Thumb, gestures.Thumb);
	InjectInto(root, hand.FirstFinger, gestures.IndexFinger);
	InjectInto(root, hand.SecondFinger, gestures.MiddleFinger);
	InjectInto(root, hand.ThirdFinger, gestures.RingFinger);
	InjectInto(root, hand.ForthFinger, gestures.PinkyFinger);
}

void HandGestureController::InjectInto(Root *root, const Thumb &digit, DigitGestures &gestures)
{
	if (const auto tipPose = digit.Tip.GetSpace().RelativeTo(root->GetSpace()))
	{
		const auto radius = 1*cm;

		const auto &touch = Make(gestures.Touch, mViewer);
		touch->SetSphere(Sphere(tipPose->Position, radius));

		// TODO: Push
		/*
		const auto &push = Make(gestures.Push);
		push->SetBox(Box(*tipPose, {1*cm, 1*cm, 1*cm}));
		push->SetDirection(?);
		*/

		root->InjectGesture(touch);
	}
	else
	{
		Unmake(gestures.Touch);
		Unmake(gestures.Push);
	}

	// TODO: Push
}

void HandGestureController::InjectInto(Root *root, const Finger &digit, DigitGestures &gestures)
{
	if (const auto tipPose = digit.Tip.GetSpace().RelativeTo(root->GetSpace()))
	{
		const auto radius = 1*cm;

		const auto &touch = Make(gestures.Touch, mViewer);
		touch->SetSphere(Sphere(tipPose->Position, radius));

		// TODO: Push
		/*
		const auto &push = Make(gestures.Push);
		push->SetBox(Box(*tipPose, {1*cm, 1*cm, 1*cm}));
		push->SetDirection(?);
		*/

		root->InjectGesture(touch);
	}
	else
	{
		Unmake(gestures.Touch);
		Unmake(gestures.Push);
	}

	// TODO: Push
}
