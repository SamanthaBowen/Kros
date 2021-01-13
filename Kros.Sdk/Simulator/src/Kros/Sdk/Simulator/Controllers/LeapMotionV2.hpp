#ifndef Kros_Sdk_Simulator_Controllers_LeapMotionV2_hpp
#define Kros_Sdk_Simulator_Controllers_LeapMotionV2_hpp

#ifdef WITH_LEAPV2

#include <atomic>
#include <Kros/XrUi/Input/Skeletons/Skeleton.hpp>

namespace Kros::Sdk::Simulator::Controllers
{
	//! \brief Provides a partial Skeleton using the Leap Motion V2 API.
	class LeapMotionV2
	{
		public:
			LeapMotionV2();
			~LeapMotionV2();

			const XrUi::Input::Skeletons::Skeleton &GetSkeleton() const;
			void SetOrigin(XrUi::Geometry::Space space);

			void Update();
		private:
			struct Impl;

			std::unique_ptr<Impl> mImpl;
			std::atomic_bool mConnected;
			XrUi::Input::Skeletons::Skeleton mSkeleton;

			void HandleConnected();
			void HandleDisconnected();
	};
}

#endif // #ifdef WITH_LEAPV2

#endif
