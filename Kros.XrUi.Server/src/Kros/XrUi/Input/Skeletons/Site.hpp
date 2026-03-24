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

#ifndef Kros_XrUi_Input_Skeletons_Site_hpp
#define Kros_XrUi_Input_Skeletons_Site_hpp

#include <memory>
#include "Kros/XrUi/Geometry/SpaceOrigin.hpp"

namespace Kros::XrUi::Input::Skeletons
{
	class Bone;
	class Skeleton;

	//! \brief Represents a site, which can either be a Joint or an EndSite, of a Skeleton.
	class Site
	{
		friend Bone;
		friend Skeleton;

		public:
			Site();
			virtual ~Site() = default;

			Geometry::Space GetSpace() const;
			std::shared_ptr<Geometry::SpaceOrigin> GetSpaceOrigin();
		private:
			std::shared_ptr<Geometry::SpaceOrigin> mSpaceOrigin;
	};
}

#endif
