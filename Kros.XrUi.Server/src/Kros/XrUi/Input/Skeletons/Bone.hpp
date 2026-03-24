/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#ifndef Kros_XrUi_Input_Skeletons_Bone_hpp
#define Kros_XrUi_Input_Skeletons_Bone_hpp

#include <memory>
#include <Kros/Aux/Input/Variable.hpp>
#include <Kros/Aux/Input/Variables/StorageVariable.hpp>
#include <Kros/Aux/Input/Variables/WrapperVariable.hpp>
#include "Kros/XrUi/Geometry/SpaceOrigin.hpp"
#include "Kros/XrUi/Geometry/Quantities.hpp"
#include "Site.hpp"

namespace Kros::XrUi::Input::Skeletons
{
	class Skeleton;

	//! \brief Represents a bone of the Skeleton.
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
			void SetLengthInnerVariable(std::shared_ptr<Aux::Input::Variable<const Geometry::Length>> lengthVariable);
		private:
			Site *mHead;
			Site *mTail;

			std::shared_ptr<Geometry::SpaceOrigin> mAutoMidpointSpaceOrigin;
			std::shared_ptr<Geometry::SpaceOrigin> mMidpointSpaceOrigin;
			std::shared_ptr<Aux::Input::Variables::StorageVariable<Geometry::Length>> mAutoLengthVariable;
			std::shared_ptr<Aux::Input::Variables::WrapperVariable<const Geometry::Length>> mLengthVariable;

			void SetHead(Site *head);
			void SetTail(Site *tail);
			void ConnectBranch(Site *branch);

			void UpdateAutoVariables();
	};
}

#endif
