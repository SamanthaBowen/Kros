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

#include "HandGestureController.hpp"

#include <Kros/XrUi/Gestures/Pointing.hpp>
#include <Kros/XrUi/Gestures/Touch.hpp>
#include <Kros/XrUi/Gestures/Grab.hpp>
#include <Kros/XrUi/Gestures/Push.hpp>
#include <Kros/XrUi/Reference/MeasurementUnits.hpp>
#include <Kros/XrUi/Scenes/Materials/SolidColorMaterial.hpp>

using namespace std;
using namespace boost::qvm;

using namespace Kros::Utils::Geometry;
using namespace Kros::XrUi;
using namespace Kros::XrUi::detail;
using namespace Kros::XrUi::detail::Parts;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Gestures;
using namespace Kros::XrUi::Input::Skeletons;
using namespace Kros::XrUi::Reference;
using namespace Kros::XrUi::Reference;
using namespace Kros::XrUi::Scenes;

using namespace Kros::Sdk::Simulator::Viewers::detail;

namespace
{
	shared_ptr<AbsoluteTouch> &Make(shared_ptr<AbsoluteTouch> &gesture, Viewer *viewer, Space space)
	{
		if (!gesture)
			gesture = make_shared<AbsoluteTouch>(viewer, move(space));

		return gesture;
	}

	shared_ptr<AbsolutePush> &Make(shared_ptr<AbsolutePush> &gesture, Viewer *viewer, Space space)
	{
		if (!gesture)
			gesture = make_shared<AbsolutePush>(viewer, move(space));

		return gesture;
	}

	shared_ptr<AbsolutePointing> &Make(shared_ptr<AbsolutePointing> &gesture, Viewer *viewer, Space space)
	{
		if (!gesture)
			gesture = make_shared<AbsolutePointing>(viewer, move(space));

		return gesture;
	}

	shared_ptr<AbsoluteGrab> &Make(shared_ptr<AbsoluteGrab> &gesture, Viewer *viewer, Space space, const Pose &pose, Length radius)
	{
		if (gesture)
		{
			gesture->SetPose(pose);
			gesture->SetRadius(radius);
		}
		else
			gesture = make_shared<AbsoluteGrab>(viewer, space, pose, radius);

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

void HandGestureController::InjectInto(XrUi::Root *root)
{
	InjectInto(root, mSkeleton->LeftArm.Hand, mLeftHand);
	InjectInto(root, mSkeleton->RightArm.Hand, mRightHand);
}

namespace
{
	vec<double, 3> NormalizedOrZero(const vec<Length, 3> &vector)
	{
		if (mag(vector) == Length::from_value(0.0))
			return zero_vec<double, 3>();
		else
			return normalized(vector);
	}

	bool FingerPointingAway
	(
		const vec<double, 3> &indexOveralDir,
		const optional<Pose> &fingerTipPose,
		const optional<Pose> &fingerDipPose
	)
	{
		// If finger not found relative to root space, allow the test to pass anyway.

		if (fingerTipPose and fingerDipPose)
		{
			const auto fingerDistalDir =
				NormalizedOrZero
				(
					fingerTipPose->Position -
					fingerDipPose->Position
				);

			return dot(indexOveralDir, fingerDistalDir) < 0.0;
		}
		else
			return true;
	}
}

void HandGestureController::InjectInto(Root *root, const Hand &hand, HandGestures &gestures)
{
	InjectIndexPointingInto(root, hand, gestures.IndexPointing);
	InjectPinchInto(root, hand, gestures.Pinch, gestures);
	// TODO: Grab

	InjectThumbInto(root, hand, gestures.Thumb);
	InjectInto(root, hand.FirstFinger, gestures.IndexFinger);
	InjectInto(root, hand.SecondFinger, gestures.MiddleFinger);
	InjectInto(root, hand.ThirdFinger, gestures.RingFinger);
	InjectInto(root, hand.ForthFinger, gestures.PinkyFinger);
}

void HandGestureController::InjectIndexPointingInto
(Root *root, const Hand &hand, shared_ptr<AbsolutePointing> &gesture)
{
	const auto rootSpace = root->GetSpace();

	const auto indexTipPose = hand.FirstFinger.Tip.GetSpace().GetRelationPose(rootSpace);
	const auto indexDipPose = hand.FirstFinger.Dip.GetSpace().GetRelationPose(rootSpace);
	const auto indexPipPose = hand.FirstFinger.Pip.GetSpace().GetRelationPose(rootSpace);
	const auto indexMcpPose = hand.FirstFinger.Mcp.GetSpace().GetRelationPose(rootSpace);
	const auto indexCmcPose = hand.FirstFinger.Cmc.GetSpace().GetRelationPose(rootSpace);

	if (indexTipPose and indexDipPose and indexPipPose and indexMcpPose and indexCmcPose)
	{
		const auto indexTipPos = indexTipPose->Position;
		const auto indexMcpPos = indexMcpPose->Position;

		const auto indexDistalDir = NormalizedOrZero(indexTipPos - indexDipPose->Position);
		const auto indexIntermediateDir = NormalizedOrZero(indexDipPose->Position - indexPipPose->Position);
		const auto indexProximalDir = NormalizedOrZero(indexPipPose->Position - indexMcpPos);
		const auto indexMetacarpalDir = NormalizedOrZero(indexMcpPos - indexCmcPose->Position);

		// Index finger pointing requires a mostly straight index finger.
		if
		(
			(dot(indexDistalDir, indexIntermediateDir) > 0.0) and
			(dot(indexIntermediateDir, indexProximalDir) > 0.0) and
			(dot(indexProximalDir, indexMetacarpalDir) > 0.0)
		)
		{
			const auto indexOveralDir = normalized(indexTipPos - indexMcpPos);

			const auto middleTipPose = hand.SecondFinger.Tip.GetSpace().GetRelationPose(rootSpace);
			const auto middleDipPose = hand.SecondFinger.Dip.GetSpace().GetRelationPose(rootSpace);
			const auto ringTipPose = hand.ThirdFinger.Tip.GetSpace().GetRelationPose(rootSpace);
			const auto ringDipPose = hand.ThirdFinger.Dip.GetSpace().GetRelationPose(rootSpace);
			const auto pinkyTipPose = hand.ForthFinger.Tip.GetSpace().GetRelationPose(rootSpace);
			const auto pinkyDipPose = hand.ForthFinger.Dip.GetSpace().GetRelationPose(rootSpace);

			// Index finger pointing requires the other fingers be pointing away.
			if
			(
				FingerPointingAway(indexOveralDir, middleTipPose, middleDipPose) and
				FingerPointingAway(indexOveralDir, ringTipPose, ringDipPose) and
				FingerPointingAway(indexOveralDir, pinkyTipPose, pinkyDipPose)
			)
			{
				const auto &indexPointing = Make(gesture, mViewer, root->GetSpace());

				indexPointing->SetRay(Ray(indexTipPos, indexOveralDir));
				root->InjectGesture(indexPointing);
			}
			else
				Unmake(gesture);
		}
		else
			Unmake(gesture);
	}
	else
		Unmake(gesture);
}

namespace
{
	struct FingerPinch
	{
		vec<Length, 3> Tip;
		vec<Length, 3> Dip;
		double TipWeight;
		double DipWeight;

		inline FingerPinch() :
			TipWeight(0.0),
			DipWeight(0.0)
		{
		}
		
		inline explicit operator bool() const
		{
			return (TipWeight > 0.125) or (DipWeight > 0.125);
		}
	};

	FingerPinch GetFingerPinch(const Space &rootSpace, const Sphere &pinchZone, const Finger &finger)
	{
		FingerPinch result;

		const auto tipPose = finger.Tip.GetSpace().GetRelationPose(rootSpace);
		const auto dipPose = finger.Dip.GetSpace().GetRelationPose(rootSpace);

		if (tipPose and dipPose)
		{
			result.Tip = tipPose->Position;
			const double tipDist = mag(result.Tip - pinchZone.Center)/pinchZone.Radius;
			result.TipWeight = max(1.0 - tipDist, 0.0);

			result.Dip = dipPose->Position;
			const double dipDist = mag(result.Dip - pinchZone.Center)/pinchZone.Radius;
			result.DipWeight = max(1.0 - dipDist, 0.0);
		}
		else
		{
			result.Tip = zero_vec<Length, 3>();
			result.TipWeight = 0.0;
			result.Dip = zero_vec<Length, 3>();
			result.DipWeight = 0.0;
		}

		return result;
	}
}

void HandGestureController::InjectPinchInto
(
	Root *root, const Hand &hand, shared_ptr<AbsoluteGrab> &gesture, HandGestures &gestures
)
{
	const auto rootSpace = root->GetSpace();

	const auto thumbMcpPose = hand.Thumb.Mcp.GetSpace().GetRelationPose(rootSpace);
	const auto thumbTipPose = hand.Thumb.Tip.GetSpace().GetRelationPose(rootSpace);
	const auto thumbDistalMidPose = hand.Thumb.DistalPhalanx.GetMidpointSpace().GetRelationPose(rootSpace);
	const auto thumbIpPose = hand.Thumb.Ip.GetSpace().GetRelationPose(rootSpace);

	if (thumbMcpPose and thumbTipPose and thumbDistalMidPose and thumbIpPose)
	{
		const auto thumbIpPos = thumbIpPose->Position;
		const auto thumbDistalDir = NormalizedOrZero(thumbTipPose->Position - thumbIpPos);
		const auto pinchZone = Sphere(thumbDistalMidPose->Position, 2.75*cm);

		array<FingerPinch, 4> fingerPinches;

		get<0>(fingerPinches) = GetFingerPinch(rootSpace, pinchZone, hand.FirstFinger);
		//get<1>(fingerPinches) = GetFingerPinch(rootSpace, pinchZone, hand.SecondFinger);
		//get<2>(fingerPinches) = GetFingerPinch(rootSpace, pinchZone, hand.ThirdFinger);
		//get<3>(fingerPinches) = GetFingerPinch(rootSpace, pinchZone, hand.ForthFinger);

		if
		(
			get<0>(fingerPinches) or
			get<1>(fingerPinches) or
			get<2>(fingerPinches) or
			get<3>(fingerPinches)
		)
		{
			vec<Length, 3> fingersAvgPos = zero_vec<Length, 3>();
			double totalWeight = 0.0;

			for (const auto &fingerPinch : fingerPinches)
			{
				fingersAvgPos += fingerPinch.TipWeight * fingerPinch.Tip;
				fingersAvgPos += fingerPinch.DipWeight * fingerPinch.Dip;
				totalWeight += fingerPinch.TipWeight + fingerPinch.DipWeight;
			}

			fingersAvgPos /= totalWeight;

			/*
				NOTE: This is supposed to project fingersAvgPos onto the distal part of the thumb.
				Is this implemented correctly?
			*/
			const auto thumbPos =
				dot(fingersAvgPos - thumbIpPos, thumbDistalDir) * thumbDistalDir + thumbIpPos;
			const auto pinchPos = (fingersAvgPos + thumbPos)/2;
			//const auto pinchPose = Pose(pinchPos, thumbTipPose->Orientation);
			const auto pinchPose = Pose(pinchPos, thumbMcpPose->Orientation);
			const auto pinchDiameter = mag(fingersAvgPos - thumbPos);

			const auto &pinch =
				Make
				(
					gesture, mViewer, root->GetSpace(),
					pinchPose, pinchDiameter/2
				);

			root->InjectGesture(pinch);
			
			/*
			if (!gestures.DebugCube)
				gestures.DebugCube = root->AddChildUnowned(make_unique<Cube>(vec<Length, 3>{ pinchDiameter, pinchDiameter, pinchDiameter }));

			gestures.DebugCube->SetMaterial(SolidColorMaterial(0.0, 1.0, 0.0));
			gestures.DebugCube->SetPose(pinchPose);
			gestures.DebugCube->SetSize(pinchDiameter, pinchDiameter, pinchDiameter);
			*/
		}
		else
		{
			Unmake(gesture);
			gestures.DebugCube = nullptr;
		}
	}
	else
	{
		Unmake(gesture);
		gestures.DebugCube = nullptr;
	}
}

void HandGestureController::InjectThumbInto(Root *root, const Hand &hand, DigitGestures &gestures)
{
	const Thumb &digit = hand.Thumb;

	if (const auto tipPose = digit.Tip.GetSpace().GetRelationPose(root->GetSpace()))
	{
		constexpr auto diameter = 1*cm;
		constexpr auto radius = diameter/2;

		const auto &touch = Make(gestures.Touch, mViewer, root->GetSpace());
		touch->SetSphere(Sphere(tipPose->Position, radius));
		root->InjectGesture(touch);

		// If the thumb is too close to a knuckle, we don't register a push gesture.
		bool knucklePinch;

		const auto thumbIndexPipRelationPose = digit.Tip.GetSpace().GetRelationPose(hand.FirstFinger.Pip.GetSpace());
		const auto thumbMiddlePipRelationPose = digit.Tip.GetSpace().GetRelationPose(hand.SecondFinger.Pip.GetSpace());
		const auto thumbRingPipRelationPose = digit.Tip.GetSpace().GetRelationPose(hand.ThirdFinger.Pip.GetSpace());
		const auto thumbIndexDipRelationPose = digit.Tip.GetSpace().GetRelationPose(hand.FirstFinger.Dip.GetSpace());
		const auto thumbMiddleDipRelationPose = digit.Tip.GetSpace().GetRelationPose(hand.SecondFinger.Dip.GetSpace());

		if
		(
			thumbIndexPipRelationPose and thumbMiddlePipRelationPose and thumbRingPipRelationPose and
			thumbIndexDipRelationPose and thumbMiddleDipRelationPose
		)
		{
			constexpr auto threshold = 3*cm;

			knucklePinch =
				(mag(thumbIndexPipRelationPose->Position) <= threshold) or
				(mag(thumbMiddlePipRelationPose->Position) <= threshold) or
				(mag(thumbRingPipRelationPose->Position) <= threshold) or
				(mag(thumbIndexDipRelationPose->Position) <= threshold) or
				(mag(thumbMiddleDipRelationPose->Position) <= threshold);
		}
		else
			knucklePinch = true;

		if (!knucklePinch)
		{
			const auto &push = Make(gestures.Push, mViewer, root->GetSpace());
			push->SetBox(Box(*tipPose, {diameter, diameter, diameter}));
			push->SetDirection(tipPose->Orientation * vec<double, 3> { 0.0, 1.0, 0.0 });
			root->InjectGesture(push);
			
			/*
			if (!gestures.DebugCube)
				gestures.DebugCube = root->AddChildUnowned(make_unique<Cube>(Material::Green, vec<Length, 3>{ diameter, diameter, diameter }));

			gestures.DebugCube->SetPose(*tipPose);
			*/
		}
		else
		{
			Unmake(gestures.Push);
			gestures.DebugCube = nullptr;
		}
	}
	else
	{
		Unmake(gestures.Touch);
		Unmake(gestures.Push);
		gestures.DebugCube = nullptr;
	}
}

void HandGestureController::InjectInto(Root *root, const Finger &digit, DigitGestures &gestures)
{
	if (const auto tipPose = digit.Tip.GetSpace().GetRelationPose(root->GetSpace()))
	{
		/*
			TODO: Ideally, begining touches should require a lot of precision and maintaining a touch should be relaxed?
			This should be implemented Widget-side.
		*/
		constexpr auto diameter = 1*cm;
		constexpr auto radius = diameter/2;

		const auto &touch = Make(gestures.Touch, mViewer, root->GetSpace());
		touch->SetSphere(Sphere(tipPose->Position, radius));
		root->InjectGesture(touch);

		const auto &push = Make(gestures.Push, mViewer, root->GetSpace());
		push->SetBox(Box(*tipPose, {diameter, diameter, diameter}));
		push->SetDirection(tipPose->Orientation * vec<double, 3> { 0.0, 1.0, 0.0 });
		root->InjectGesture(push);

		/*
		if (!gestures.DebugCube)
			gestures.DebugCube = root->AddChildUnowned(make_unique<Cube>(Material::Green, vec<Length, 3>{ diameter, diameter, diameter }));

		gestures.DebugCube->SetPose(*tipPose);
		*/
	}
	else
	{
		Unmake(gestures.Touch);
		Unmake(gestures.Push);

		gestures.DebugCube = nullptr;
	}
}
