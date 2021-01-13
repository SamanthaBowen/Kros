#ifndef Kros_Sdk_Simulator_Controllers_RemoteSkeletonController_hpp
#define Kros_Sdk_Simulator_Controllers_RemoteSkeletonController_hpp

#include <atomic>
#include <string_view>
#include <Kros/XrUi/Input/Skeletons/Skeleton.hpp>

#include "SkeletonController.hpp"
#include "RemoteSkeletonAuthority.hpp"

namespace Kros::Sdk::Simulator::Controllers
{
	//! \brief Provides a Skeleton using a remote skeleton server.
	class RemoteSkeletonController
	{
		public:
			RemoteSkeletonController(const RemoteSkeletonAuthority &authority);
			~RemoteSkeletonController();

			const XrUi::Input::Skeletons::Skeleton &GetSkeleton() const;
			void SetOrigin(XrUi::Geometry::Space space);

			void Update();
		private:
			struct Impl;

			std::unique_ptr<Impl> mImpl;
			XrUi::Input::Skeletons::Skeleton mSkeleton;
	};
}

#endif
