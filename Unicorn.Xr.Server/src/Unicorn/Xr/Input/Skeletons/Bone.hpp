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
			Bone(Site *site0);

			Site *GetTailSite();

			Geometry::Space GetMidpointSpace() const;
			void SetMidpointCurrentSpace(Geometry::Space midpointCurrentSpace);
			std::shared_ptr<Aux::Input::State<const Geometry::Length>> GetLengthState() const;
			void SetLengthState(std::shared_ptr<Aux::Input::State<const Geometry::Length>> lengthState);
		private:
			Site *mSite0;
			Site *mSite1;

			std::shared_ptr<Geometry::SpaceOrigin> mAutoMidpointSpaceOrigin;
			std::shared_ptr<Geometry::SpaceOrigin> mMidpointSpaceOrigin;
			std::shared_ptr<Aux::Input::StorageState<Geometry::Length>> mAutoLengthState;
			std::shared_ptr<Aux::Input::State<const Geometry::Length>> mLengthState;

			void SetSite0(Site *site0);
			void SetSite1(Site *site1);
			void ConnectBranch(Site *branch);

			void UpdateAutoStates();
	};
}

#endif
