#ifndef Unicorn_Sdk_Simulator_Controllers_SkeletonController_hpp
#define Unicorn_Sdk_Simulator_Controllers_SkeletonController_hpp

#include <Unicorn/Aux/Input/Controller.hpp>
#include <Unicorn/Xr/Input/Skeletons/Skeleton.hpp>

namespace Unicorn::Sdk::Simulator::Controllers
{
	class SkeletonController :
		public Aux::Input::Controller
	{
		public:
			SkeletonController();

			void SetOrigin(Xr::Geometry::Space space);
			virtual void Update() = 0;

			const Xr::Input::Skeletons::Skeleton &GetSkeleton() const;
		private:
			Xr::Input::Skeletons::Skeleton mSkeleton;
	};
}

#endif
