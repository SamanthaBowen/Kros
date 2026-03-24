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

#ifndef Kros_Aux_Input_OisKeyCodeMapping_hpp
#define Kros_Aux_Input_OisKeyCodeMapping_hpp

#include "Kros/Aux/Input/Component.hpp"
#include <OISKeyboard.h>

namespace Kros::Aux::Input
{
	class OisKeyCodeMapping
	{
		public:
			OisKeyCodeMapping();
		private:
			std::unordered_map<Component<void>, OIS::KeyCode> oisKeyCodesByComponent;
			std::unordered_map<OIS::KeyCode, Component<void>> componentsByOisKeyCode;

			void AddMapping(OIS::KeyCode oisKeyCode, Component<void> component);
	};
}

#endif
