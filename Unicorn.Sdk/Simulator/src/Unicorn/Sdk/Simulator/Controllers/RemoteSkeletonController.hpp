#ifndef Unicorn_Sdk_Simulator_Controllers_RemoteSkeletonController_hpp
#define Unicorn_Sdk_Simulator_Controllers_RemoteSkeletonController_hpp

#include <atomic>
#include <string_view>
#include <Unicorn/Xr/Input/Skeletons/Skeleton.hpp>

#include "SkeletonController.hpp"
#include "RemoteSkeletonAuthority.hpp"

namespace Unicorn::Sdk::Simulator::Controllers
{
	//! \brief Provides a Skeleton using a remote skeleton server.
	class RemoteSkeletonController
	{
		public:
			RemoteSkeletonController(const RemoteSkeletonAuthority &authority);
			~RemoteSkeletonController();

			const Xr::Input::Skeletons::Skeleton &GetSkeleton() const;
			void SetOrigin(Xr::Geometry::Space space);

			void Update();
		private:
			struct Impl;

			std::unique_ptr<Impl> mImpl;
			Xr::Input::Skeletons::Skeleton mSkeleton;
	};
}

#endif
