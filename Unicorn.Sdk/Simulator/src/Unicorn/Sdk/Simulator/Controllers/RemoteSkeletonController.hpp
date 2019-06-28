#ifndef Unicorn_Sdk_Simulator_Controllers_RemoteSkeletonController_hpp
#define Unicorn_Sdk_Simulator_Controllers_RemoteSkeletonController_hpp

#include <atomic>
#include <string_view>
#include <Unicorn/Xr/Input/Skeletons/Skeleton.hpp>

namespace Unicorn::Sdk::Simulator::Controllers
{
	class RemoteSkeletonController
	{
		public:
			// TODO: Utils::utf8_view
			RemoteSkeletonController(std::string_view serverAddress, std::string_view passphrase);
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
