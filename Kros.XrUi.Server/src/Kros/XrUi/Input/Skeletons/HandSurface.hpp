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

#ifndef Kros_XrUi_Input_Skeletons_HandSurface_hpp
#define Kros_XrUi_Input_Skeletons_HandSurface_hpp

#include <memory>
#include <Kros/Aux/Input/Variable.hpp>

#include "Kros/XrUi/Geometry/Quantities.hpp"
#include "EndSite.hpp"

namespace Kros::XrUi::Input::Skeletons
{
	//! \brief Represents a surface of a Hand.
	class HandSurface
	{
		public:
			EndSite Center;

			// TODO: std::shared_ptr<Aux::Input::State<const boost::qvm::vec<Geometry::Length, 2>>> GetSizeState() const;
			// TODO: void SetSizeState(std::shared_ptr<Aux::Input::State<const boost::qvm::vec<Geometry::Length, 2>>> sizeState);
			// TODO: Curvature States?
		private:
			// TODO: std::shared_ptr<Aux::Input::State<const boost::qvm::vec<Geometry::Length, 2>>> mSizeState;
			// TODO: mAutoSizeState;
			// TODO: mWidthState? mHeightState? Construct SizeState in GetSizeState?
	};
}

#endif
