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

#ifndef Kros_XrUi_Input_Skeletons_Joint_hpp
#define Kros_XrUi_Input_Skeletons_Joint_hpp

#include <memory>
#include <boost/qvm/quat.hpp>
#include <boost/signals2/connection.hpp>
#include <Kros/Aux/Input/Variable.hpp>
#include <Kros/Aux/Input/Variables/StorageVariable.hpp>
#include <Kros/Aux/Input/Variables/WrapperVariable.hpp>

#include "Site.hpp"
#include "Bone.hpp"

namespace Kros::XrUi::Input::Skeletons
{
	class Skeleton;

	//! \brief Represents a joint of a Skeleton.
	class Joint final :
		public Site
	{
		friend Skeleton;

		public:
			Joint();
			virtual ~Joint() override = default;

			//! \brief Get the variable object representing the orientation of the child bone relative to the parent bone.
			std::shared_ptr<Aux::Input::Variable<const boost::qvm::quat<double>>> GetBendVariable() const;
			
			void SetBendInnerVariable(std::shared_ptr<Aux::Input::Variable<const boost::qvm::quat<double>>> bendVariable);
		private:
			Bone *mBone;

			std::shared_ptr<Aux::Input::Variables::StorageVariable<boost::qvm::quat<double>>> mAutoBendVariable;
			std::shared_ptr<Aux::Input::Variables::WrapperVariable<const boost::qvm::quat<double>>> mBendVariable;

			boost::signals2::scoped_connection mBoneSpaceRelationChangedConnection;

			void SetBone(Bone *bone);

			void HandleBoneSpaceRelationChanged
			(
				const Geometry::SpaceRelation &oldRelation,
				const Geometry::SpaceRelation &newRelation
			);
	};
}

#endif
