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

#include "Skeleton.hpp"

#include <boost/uuid/nil_generator.hpp>

#include "Kros/Aux/Input/Session.hpp"

using namespace std;
using namespace boost::uuids;
using namespace Kros::Utils;
using namespace Kros::Utils::Text;
using namespace Kros::Core;
using namespace Kros::Aux::Input;

namespace
{
	template <typename T>
	Component<T> ExportSkeletonComponent(utf8 name)
	{
		ComponentInfo info;
		info.Name = name;

		return
			Session::GetInstance().ExportComponent<T>
			(
				Id(nil_uuid(), "0.Kros.Aux.Input.Skeleton" + name),
				move(info)
			);
	}
}

namespace Kros::Aux::Input::Components
{
	Component Skeleton::Skeleton = ExportSkeletonComponent<void>("");

	Component Skeleton::LeftArm = ExportSkeletonComponent<void>("Left Arm");
	Component Skeleton::RightArm = ExportSkeletonComponent<void>("Right Arm");

	Component Skeleton::Arm::Shoulder = ExportSkeletonComponent<void>("Arm.Shoulder");
	Component Skeleton::Arm::UpperArm = ExportSkeletonComponent<void>("Arm.Upper Arm");
	Component Skeleton::Arm::Elbow = ExportSkeletonComponent<void>("Arm.Elbow");
	Component Skeleton::Arm::Forearm = ExportSkeletonComponent<void>("Arm.Forearm");
	Component Skeleton::Arm::Hand = ExportSkeletonComponent<void>("Arm.Hand");

	Component Skeleton::Hand::Carpus = ExportSkeletonComponent<void>("Hand.Carpus");
	Component Skeleton::Hand::Thumb = ExportSkeletonComponent<void>("Hand.Thumb");
	Component Skeleton::Hand::FirstFinger = ExportSkeletonComponent<void>("Hand.First Finger");
	Component Skeleton::Hand::SecondFinger = ExportSkeletonComponent<void>("Hand.Second Finger");
	Component Skeleton::Hand::ThirdFinger = ExportSkeletonComponent<void>("Hand.Third Finger");
	Component Skeleton::Hand::ForthFinger = ExportSkeletonComponent<void>("Hand.Forth Finger");

	Component Skeleton::Digit::Cmc = ExportSkeletonComponent<void>("Digit.CMC");
	Component Skeleton::Digit::Metacarpal = ExportSkeletonComponent<void>("Digit.Metacarpal");
	Component Skeleton::Digit::Mcp = ExportSkeletonComponent<void>("Digit.MCP");
	Component Skeleton::Digit::ProximalPhalanx = ExportSkeletonComponent<void>("Digit.Proximal Phalanx");
	Component Skeleton::Digit::DistalPhalanx = ExportSkeletonComponent<void>("Digit.Distal Phalanx");
	Component Skeleton::Digit::Tip = ExportSkeletonComponent<void>("Digit.Tip");

	Component Skeleton::Thumb::Ip = ExportSkeletonComponent<void>("Thumb.IP");

	Component Skeleton::Finger::Pip = ExportSkeletonComponent<void>("Finger.PIP");
	Component Skeleton::Finger::IntermediatePhalanx = ExportSkeletonComponent<void>("Finger.Intermediate Phalanx");
	Component Skeleton::Finger::Dip = ExportSkeletonComponent<void>("Finger.DIP");
}
