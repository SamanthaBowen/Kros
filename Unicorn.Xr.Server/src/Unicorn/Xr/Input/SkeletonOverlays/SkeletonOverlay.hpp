#ifndef Unicorn_Xr_Input_SkeletonOverlay_SkeletonOverlay_hpp
#define Unicorn_Xr_Input_SkeletonOverlay_SkeletonOverlay_hpp

#include <memory>
#include "Unicorn/Xr/Entity.hpp"
#include "Unicorn/Xr/Input/Skeletons/Skeleton.hpp"

namespace Unicorn::Xr::Input::SkeletonOverlays
{
	class SkeletonOverlay :
		public Entity
	{
		public:
			SkeletonOverlay(Skeletons::Skeleton *skeleton);
		private:
			Skeletons::Skeleton *mSkeleton;

			void Add(Skeletons::Arm &arm);
			void Add(Skeletons::Bone &bone);
			void Add(Skeletons::Finger &finger);
			void Add(Skeletons::Hand &hand);
			void Add(Skeletons::Site &site);
			void Add(Skeletons::Thumb &thumb);
	};
}

#endif
