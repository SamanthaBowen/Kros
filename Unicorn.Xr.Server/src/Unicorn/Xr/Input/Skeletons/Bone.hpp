#ifndef Unicorn_Xr_Input_Skeletons_Bone_hpp
#define Unicorn_Xr_Input_Skeletons_Bone_hpp

#include <memory>
#include <Unicorn/Aux/Input/State.hpp>
#include <Unicorn/Aux/Input/StorageState.hpp>
#include "Unicorn/Xr/Geometry/SpaceOrigin.hpp"
#include "Unicorn/Xr/Geometry/Quantities.hpp"
#include "Site.hpp"

namespace Unicorn::Xr::Input::Skeletons
{
	class Skeleton;

	class Bone
	{
		friend Skeleton;

		public:
			Bone();
			Bone(Site *head);

			Site *GetTail();

			Geometry::Space GetMidpointSpace() const;
			std::shared_ptr<Geometry::SpaceOrigin> GetMidpointSpaceOrigin();
			std::shared_ptr<Aux::Input::State<const Geometry::Length>> GetLengthState() const;
			void SetLengthState(std::shared_ptr<Aux::Input::State<const Geometry::Length>> lengthState);
		private:
			Site *mHead;
			Site *mTail;

			std::shared_ptr<Geometry::SpaceOrigin> mAutoMidpointSpaceOrigin;
			std::shared_ptr<Geometry::SpaceOrigin> mMidpointSpaceOrigin;
			std::shared_ptr<Aux::Input::StorageState<Geometry::Length>> mAutoLengthState;
			std::shared_ptr<Aux::Input::State<const Geometry::Length>> mLengthState;

			void SetHead(Site *head);
			void SetTail(Site *tail);
			void ConnectBranch(Site *branch);

			void UpdateAutoStates();
	};
}

#endif
