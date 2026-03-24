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

#ifndef Kros_XrUi_Input_Skeletons_EndSite_hpp
#define Kros_XrUi_Input_Skeletons_EndSite_hpp

#include "Site.hpp"

namespace Kros::XrUi::Input::Skeletons
{
	//! \brief Represents a end site (such as a finger tip) of the Skeleton.
	class EndSite final :
		public Site
	{
		public:
			virtual ~EndSite() override = default;
	};
}

#endif
