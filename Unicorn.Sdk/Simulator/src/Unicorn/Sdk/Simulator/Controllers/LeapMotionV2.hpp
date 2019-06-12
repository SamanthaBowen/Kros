#ifndef Unicorn_Sdk_Simulator_Controllers_LeapMotionV2_hpp
#define Unicorn_Sdk_Simulator_Controllers_LeapMotionV2_hpp

#include <Unicorn/Xr/Input/Skeletons/Skeleton.hpp>

namespace Unicorn::Sdk::Simulator::Controllers
{
	class LeapMotionV2
	{
		public:
			LeapMotionV2();
			~LeapMotionV2();

			const Xr::Input::Skeletons::Skeleton &GetSkeleton() const;
			void SetOrigin(Xr::Geometry::Space space);
		private:
			struct Impl;

			std::unique_ptr<Impl> mImpl;
			Xr::Input::Skeletons::Skeleton mSkeleton;

			void HandleConnected();
			void HandleFrame();
	};
}

#endif
