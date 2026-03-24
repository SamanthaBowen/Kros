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

#ifndef Kros_XrUi_Input_Skeletons_Finger_hpp
#define Kros_XrUi_Input_Skeletons_Finger_hpp

#include "Joint.hpp"
#include "Bone.hpp"
#include "EndSite.hpp"

namespace Kros::XrUi::Input::Skeletons
{
	//! \brief Represents a finger (not a thumb) of a Hand.
	class Finger
	{
		public:
			Joint Cmc;					//!< Carpometacarpal (CMC) joint
			Bone Metacarpal;			//!< Metacarpal bone
			Joint Mcp;					//!< Metacarpophalangeal (MCP) joint
			Bone ProximalPhalanx;		//!< Proximal Phalanx bone
			Joint Pip;					//!< Proximal Interphalangeal (PIP) joint
			Bone IntermediatePhalanx;	//!< Intermediate Phalanx bone
			Joint Dip;					//!< Distal Interphalangeal (DIP) joint
			Bone DistalPhalanx;			//!< Distal Phalanx bone
			EndSite Tip;				//!< Tip of this Finger

			Finger();
	};
}

#endif
