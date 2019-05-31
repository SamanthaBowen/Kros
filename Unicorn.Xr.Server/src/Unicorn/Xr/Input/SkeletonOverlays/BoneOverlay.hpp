#ifndef Unicorn_Xr_Input_SkeletonOverlays_BoneOverlay_hpp
#define Unicorn_Xr_Input_SkeletonOverlays_BoneOverlay_hpp

#include "Unicorn/Xr/Entity.hpp"
#include "Unicorn/Xr/detail/Parts/Cube.hpp"
#include "Unicorn/Xr/Input/Skeletons/Bone.hpp"

namespace Unicorn::Xr::detail::Parts
{
	class Cube;
}

namespace Unicorn::Xr::Input::SkeletonOverlays
{
	class BoneOverlay :
		public Entity
	{
		public:
			BoneOverlay(Skeletons::Bone *bone);
			~BoneOverlay();
		private:
			Skeletons::Bone *mBone;
			std::unique_ptr<Xr::detail::Parts::Cube> mCube;
	};
}

#endif
