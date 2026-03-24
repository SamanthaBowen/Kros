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

#ifndef Kros_XrUi_Input_SkeletonOverlays_SiteOverlay_hpp
#define Kros_XrUi_Input_SkeletonOverlays_SiteOverlay_hpp

#include "Kros/XrUi/StylableEntity.hpp"
#include "Kros/XrUi/detail/Parts/Cube.hpp"
#include "Kros/XrUi/Input/Skeletons/Site.hpp"

namespace Kros::XrUi::detail::Parts
{
	class Cube;
}

namespace Kros::XrUi::Input::SkeletonOverlays
{
	//! \brief Entity to represent a skeleton Site.
	class SiteOverlay :
		public StylableEntity
	{
		public:
			SiteOverlay(const Skeletons::Site *site);
			virtual ~SiteOverlay();
		protected:
			virtual void HandleParentChanged(Entity *oldParent, Entity *newParent) override;
			virtual void HandleEffectiveStyleChanged(const Styling::Style &oldStyle, const Styling::Style &newStyle) override;
		private:
			const Skeletons::Site *mSite;
			std::unique_ptr<XrUi::detail::Parts::Cube> mCube;

			boost::signals2::scoped_connection mBendChangedConnection;
			boost::signals2::scoped_connection mSpaceRelationChangedConnection;

			void HandleBendChanged(const boost::qvm::quat<double> &oldBend, const boost::qvm::quat<double> &newBend);

			void HandleSpaceRelationChanged
			(
				const Geometry::SpaceRelation &oldRelation,
				const Geometry::SpaceRelation &newRelation
			);
	};
}

#endif
