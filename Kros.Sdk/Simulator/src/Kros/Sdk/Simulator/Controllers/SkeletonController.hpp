#ifndef Kros_Sdk_Simulator_Controllers_SkeletonController_hpp
#define Kros_Sdk_Simulator_Controllers_SkeletonController_hpp

#include <Kros/Aux/Input/Controller.hpp>
#include <Kros/XrUi/Input/Skeletons/Skeleton.hpp>

namespace Kros::Sdk::Simulator::Controllers
{
	class SkeletonController :
		public Aux::Input::Controller
	{
		public:
			SkeletonController();

			void SetOrigin(XrUi::Geometry::Space space);
			virtual void Update() = 0;

			const XrUi::Input::Skeletons::Skeleton &GetSkeleton() const;
		private:
			XrUi::Input::Skeletons::Skeleton mSkeleton;
	};
}

#endif
