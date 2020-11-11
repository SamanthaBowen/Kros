#ifndef Unicorn_Sdk_Simulator_Controllers_LeapMotionV2_hpp
#define Unicorn_Sdk_Simulator_Controllers_LeapMotionV2_hpp

#ifdef WITH_LEAPV2

#include <atomic>
#include <Unicorn/Xr/Input/Skeletons/Skeleton.hpp>

namespace Unicorn::Sdk::Simulator::Controllers
{
	//! \brief Provides a partial Skeleton using the Leap Motion V2 API.
	class LeapMotionV2
	{
		public:
			LeapMotionV2();
			~LeapMotionV2();

			const Xr::Input::Skeletons::Skeleton &GetSkeleton() const;
			void SetOrigin(Xr::Geometry::Space space);

			void Update();
		private:
			struct Impl;

			std::unique_ptr<Impl> mImpl;
			std::atomic_bool mConnected;
			Xr::Input::Skeletons::Skeleton mSkeleton;

			void HandleConnected();
			void HandleDisconnected();
	};
}

#endif // #ifdef WITH_LEAPV2

#endif
