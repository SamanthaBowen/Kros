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

#ifndef Kros_Sdk_Simulator_Mockups_Navigator_MiniPathSegment_hpp
#define Kros_Sdk_Simulator_Mockups_Navigator_MiniPathSegment_hpp

#include <Kros/XrUi/MovableEntity.hpp>

#include "Kros/XrUi/detail/Parts/Cube.hpp"
#include "Kros/XrUi/detail/Parts/IsoscelesTriangularPrism.hpp"

namespace Kros::Sdk::Simulator::Mockups::Navigator
{
	//! \brief Mockup geolocation navigation path segment on a Minimap.
	class MiniPathSegment :
		public XrUi::MovableEntity
	{
		public:
			MiniPathSegment(XrUi::Geometry::Length length);
		private:
			std::unique_ptr<XrUi::detail::Parts::Cube> mLine;
			std::unique_ptr<XrUi::detail::Parts::IsoscelesTriangularPrism> mArrow;
	};
}

#endif
