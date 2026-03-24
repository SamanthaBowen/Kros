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

#include "SkeletonController.hpp"

#include <Kros/Aux/Input/Components/Skeleton.hpp>
#include <Kros/XrUi/Input/Components/Skeleton.hpp>

using namespace std;
using namespace Kros::Aux::Input;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Input;
using namespace Kros::Sdk::Simulator::Controllers;

namespace AuxInputComponents = Kros::Aux::Input::Components;
namespace XrUiInputComponents = Kros::XrUi::Input::Components;

namespace
{
	void Add(Controller::ControllerBuilder &builder, Path<void> path, const Skeletons::Joint &joint)
	{
		//builder.AddField(path, joint);
		builder.AddField(path / XrUiInputComponents::Skeleton::Site::Space, joint.GetSpace());
		builder.AddField(path / XrUiInputComponents::Skeleton::Joint::Bend, joint.GetBendVariable());
	}

	void Add(Controller::ControllerBuilder &builder, Path<void> path, const Skeletons::EndSite &endSite)
	{
		//builder.AddField(path, endSite);
		builder.AddField(path / XrUiInputComponents::Skeleton::Site::Space, endSite.GetSpace());
	}

	void Add(Controller::ControllerBuilder &builder, Path<void> path, const Skeletons::Bone &bone)
	{
		//builder.AddField(path, bone);
		builder.AddField(path / XrUiInputComponents::Skeleton::Bone::Midpoint, bone.GetMidpointSpace());
		builder.AddField(path / XrUiInputComponents::Skeleton::Bone::Length, bone.GetLengthVariable());
	}

	void Add(Controller::ControllerBuilder &builder, Path<void> path, const Skeletons::HandSurface &handSurface)
	{
		//builder.AddField(path, handSurface);
		Add(builder, path / XrUiInputComponents::Skeleton::HandSurface::Center, handSurface.Center);
	}

	void Add(Controller::ControllerBuilder &builder, Path<void> path, const Skeletons::Thumb &thumb)
	{
		//builder.AddField(path, thumb);
		Add(builder, path / AuxInputComponents::Skeleton::Thumb::Cmc, thumb.Cmc);
		Add(builder, path / AuxInputComponents::Skeleton::Thumb::Metacarpal, thumb.Metacarpal);
		Add(builder, path / AuxInputComponents::Skeleton::Thumb::Mcp, thumb.Mcp);
		Add(builder, path / AuxInputComponents::Skeleton::Thumb::ProximalPhalanx, thumb.ProximalPhalanx);
		Add(builder, path / AuxInputComponents::Skeleton::Thumb::Ip, thumb.Ip);
		Add(builder, path / AuxInputComponents::Skeleton::Thumb::DistalPhalanx, thumb.DistalPhalanx);
		Add(builder, path / AuxInputComponents::Skeleton::Thumb::Tip, thumb.Tip);
	}

	void Add(Controller::ControllerBuilder &builder, Path<void> path, const Skeletons::Finger &finger)
	{
		//builder.AddField(path, finger);
		Add(builder, path / AuxInputComponents::Skeleton::Finger::Cmc, finger.Cmc);
		Add(builder, path / AuxInputComponents::Skeleton::Finger::Metacarpal, finger.Metacarpal);
		Add(builder, path / AuxInputComponents::Skeleton::Finger::Mcp, finger.Mcp);
		Add(builder, path / AuxInputComponents::Skeleton::Finger::ProximalPhalanx, finger.ProximalPhalanx);
		Add(builder, path / AuxInputComponents::Skeleton::Finger::Pip, finger.Pip);
		Add(builder, path / AuxInputComponents::Skeleton::Finger::IntermediatePhalanx, finger.IntermediatePhalanx);
		Add(builder, path / AuxInputComponents::Skeleton::Finger::Dip, finger.Dip);
		Add(builder, path / AuxInputComponents::Skeleton::Finger::DistalPhalanx, finger.DistalPhalanx);
		Add(builder, path / AuxInputComponents::Skeleton::Finger::Tip, finger.Tip);
	}

	void Add(Controller::ControllerBuilder &builder, Path<void> path, const Skeletons::Hand &hand)
	{
		//builder.AddField(path, hand);
		Add(builder, path / AuxInputComponents::Skeleton::Hand::Carpus, hand.Carpus);
		Add(builder, path / AuxInputComponents::Skeleton::Hand::Palm, hand.Palm);
		Add(builder, path / AuxInputComponents::Skeleton::Hand::Back, hand.Back);
		Add(builder, path / AuxInputComponents::Skeleton::Hand::Thumb, hand.Thumb);
		Add(builder, path / AuxInputComponents::Skeleton::Hand::FirstFinger, hand.FirstFinger);
		Add(builder, path / AuxInputComponents::Skeleton::Hand::SecondFinger, hand.SecondFinger);
		Add(builder, path / AuxInputComponents::Skeleton::Hand::ThirdFinger, hand.ThirdFinger);
		Add(builder, path / AuxInputComponents::Skeleton::Hand::ForthFinger, hand.ForthFinger);
	}

	void Add(Controller::ControllerBuilder &builder, Path<void> path, const Skeletons::Arm &arm)
	{
		//builder.AddField(path, arm);

		Add(builder, path / AuxInputComponents::Skeleton::Arm::Shoulder, arm.Shoulder);
		Add(builder, path / AuxInputComponents::Skeleton::Arm::UpperArm, arm.UpperArm);
		Add(builder, path / AuxInputComponents::Skeleton::Arm::Elbow, arm.Elbow);
		Add(builder, path / AuxInputComponents::Skeleton::Arm::Forearm, arm.Forearm);

		// TODO: Should Wrist be a part of Hand, or Arm?
		Add(builder, path / AuxInputComponents::Skeleton::Arm::Hand / AuxInputComponents::Skeleton::Hand::Wrist, arm.Wrist);

		Add(builder, path / AuxInputComponents::Skeleton::Arm::Hand, arm.Hand);
	}

	Controller::ControllerBuilder GenerateBuilder(const Skeletons::Skeleton &skeleton)
	{
		Controller::ControllerBuilder builder;
		//builder.AddField(Skeleton::Skeleton, skeleton);

		Add(builder, AuxInputComponents::Skeleton::Skeleton / AuxInputComponents::Skeleton::LeftArm, skeleton.LeftArm);
		Add(builder, AuxInputComponents::Skeleton::Skeleton / AuxInputComponents::Skeleton::RightArm, skeleton.RightArm);

		return builder;
	}
}

SkeletonController::SkeletonController() :
	SkeletonController(make_unique<Skeletons::Skeleton>())
{
}

SkeletonController::SkeletonController(unique_ptr<Skeletons::Skeleton> skeleton) :
	Controller
	(
		Controller::ControllerBuilder()
			//.AddField()
	),
	mSkeleton(move(skeleton))
{
}

void SkeletonController::SetOrigin(Space space)
{
	return mSkeleton->GetSpaceOrigin()->Update(space, SpaceRelation::GetIdentity());
}

Skeletons::Skeleton &SkeletonController::GetSkeletonImpl()
{
	return *mSkeleton;
}

const Skeletons::Skeleton &SkeletonController::GetSkeleton() const
{
	return *mSkeleton;
}
