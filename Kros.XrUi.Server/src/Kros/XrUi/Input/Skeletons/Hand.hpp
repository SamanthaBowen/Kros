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

#ifndef Kros_XrUi_Input_Skeletons_Hand_hpp
#define Kros_XrUi_Input_Skeletons_Hand_hpp

#include "Kros/XrUi/Handedness.hpp"

#include "Bone.hpp"
#include "HandSurface.hpp"
#include "Thumb.hpp"
#include "Finger.hpp"

namespace Kros::XrUi::Input::Skeletons
{
	class Joint;

	//! \brief Represents a hand of an Arm.
	class Hand
	{
		public:
			Bone Carpus;
			HandSurface Palm;
			HandSurface Back;
			Thumb Thumb;
			Finger FirstFinger;		//!< The first finger, also called the index finger.
			Finger SecondFinger;	//!< The second finger, also called the middle finger.
			Finger ThirdFinger;		//!< The third finger, also called the ring finger.
			Finger ForthFinger;		//!< The forth finger, also called the pinky.

			Hand(Handedness side, Joint *wrist);
	};
}

#endif
