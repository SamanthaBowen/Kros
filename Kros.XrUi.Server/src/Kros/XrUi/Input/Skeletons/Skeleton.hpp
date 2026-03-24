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

#ifndef Kros_XrUi_Input_Skeletons_Skeleton_hpp
#define Kros_XrUi_Input_Skeletons_Skeleton_hpp

#include <Kros/Aux/Input/Variable.hpp>

#include "Kros/XrUi/Geometry/Space.hpp"
#include "Kros/XrUi/Geometry/SpaceOrigin.hpp"
#include "Arm.hpp"

namespace Kros::XrUi::Input::Skeletons
{
	class Joint;
	class Bone;
	class EndSite;

	class Arm;
	class Hand;
	class Thumb;
	class Finger;

	//! \brief Represents a human skeleton as an input.
	class Skeleton
	{
		friend Arm;
		friend Hand;
		friend Thumb;
		friend Finger;

		private:
			static void ConnectChain(Site& node0);
			static void ConnectChain(Joint& node0, Bone& node1);
			static void ConnectChain(Bone& node0, Joint& node1);
			static void ConnectChain(Bone& node0, EndSite& node1);

			template <typename N0, typename N1, typename N2, typename... NR>
			static void ConnectChain(N0 &node0, N1 &node1, N2 &node2, NR&... nodesRemaining);

			static void ConnectTree(Bone& root, Site& branch);

			template <typename Root, typename B0, typename B1, typename... BR>
			static void ConnectTree(Root &root, B0 &branch0, B1 &branch1, BR&... branchesRemaining);

			std::shared_ptr<Geometry::SpaceOrigin> mOrigin;
		public:
			//static std::shared_ptr<Aux::Input::Variable<const Geometry::Space>> CreateVariable(const std::shared_ptr<Geometry::SpaceOrigin> &spaceOrigin)?;

			Arm LeftArm;
			Arm RightArm;

			Skeleton();

			Geometry::Space GetSpace() const;
			std::shared_ptr<Geometry::SpaceOrigin> GetSpaceOrigin();
	};

	template <typename N0, typename N1, typename N2, typename... NR>
	inline void Skeleton::ConnectChain(N0 &node0, N1 &node1, N2 &node2, NR&... nodesRemaining)
	{
		ConnectChain(node0, node1);
		ConnectChain(node1, node2, nodesRemaining...);
	}

	template <typename Root, typename B0, typename B1, typename... BR>
	inline void Skeleton::ConnectTree(Root &root, B0 &branch0, B1 &branch1, BR&... branchesRemaining)
	{
		ConnectTree(root, branch0);
		ConnectTree(root, branch1, branchesRemaining...);
	}
}

#endif
