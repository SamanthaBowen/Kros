#ifndef Unicorn_Xr_Input_Skeletons_Bone_hpp
#define Unicorn_Xr_Input_Skeletons_Bone_hpp

#include <memory>
#include <Unicorn/Aux/Input/Variable.hpp>
#include <Unicorn/Aux/Input/StorageVariable.hpp>
#include "Unicorn/Xr/Geometry/SpaceOrigin.hpp"
#include "Unicorn/Xr/Geometry/Quantities.hpp"
#include "Site.hpp"

namespace Unicorn::Xr::Input::Skeletons
{
	class Skeleton;

	/*!
		\brief Represents a bone of the Skeleton.
	*/
	class Bone
	{
		friend Skeleton;

		public:
			Bone();
			Bone(Site *head);

			Site *GetTail();

			Geometry::Space GetMidpointSpace() const;
			std::shared_ptr<Geometry::SpaceOrigin> GetMidpointSpaceOrigin();
			std::shared_ptr<Aux::Input::Variable<const Geometry::Length>> GetLengthVariable() const;
			void SetLengthVariable(std::shared_ptr<Aux::Input::Variable<const Geometry::Length>> lengthVariable);
		private:
			Site *mHead;
			Site *mTail;

			std::shared_ptr<Geometry::SpaceOrigin> mAutoMidpointSpaceOrigin;
			std::shared_ptr<Geometry::SpaceOrigin> mMidpointSpaceOrigin;
			std::shared_ptr<Aux::Input::StorageVariable<Geometry::Length>> mAutoLengthVariable;
			std::shared_ptr<Aux::Input::Variable<const Geometry::Length>> mLengthVariable;

			void SetHead(Site *head);
			void SetTail(Site *tail);
			void ConnectBranch(Site *branch);

			void UpdateAutoVariables();
	};
}

#endif
