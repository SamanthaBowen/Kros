#ifndef Unicorn_Xr_Input_Skeletons_Skeleton_hpp
#define Unicorn_Xr_Input_Skeletons_Skeleton_hpp

#include <Unicorn/Aux/Input/Variable.hpp>

#include "Unicorn/Xr/Geometry/Space.hpp"
#include "Unicorn/Xr/Geometry/SpaceOrigin.hpp"
#include "Arm.hpp"

namespace Unicorn::Xr::Input::Skeletons
{
	class Joint;
	class Bone;
	class EndSite;

	class Arm;
	class Hand;
	class Thumb;
	class Finger;

	/*!
		\brief Represents a human skeleton as an input.
	*/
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
