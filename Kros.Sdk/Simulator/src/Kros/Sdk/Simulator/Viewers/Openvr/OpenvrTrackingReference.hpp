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

#ifndef Kros_Sdk_Simulator_Viewers_Openvr_OpenvrTrackingReference_hpp
#define Kros_Sdk_Simulator_Viewers_Openvr_OpenvrTrackingReference_hpp

#ifdef KROS_WITH_OPENVR

#include "OpenvrTrackedEntity.hpp"

namespace Kros::Sdk::Simulator::Viewers
{
	class OpenvrViewer;

	namespace Openvr
	{
		class OpenvrTrackingReference :
			public OpenvrTrackedEntity
		{
			friend class Viewers::OpenvrViewer;

			protected:
				OpenvrTrackingReference(OpenvrViewer *viewer, uint32_t index);
		};
	}
}

#endif // #ifdef KROS_WITH_OPENVR

#endif
