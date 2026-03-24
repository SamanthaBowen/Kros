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

#ifndef Kros_Sdk_Simulator_Mockups_Statuses_RlPointTrackingStatus_hpp
#define Kros_Sdk_Simulator_Mockups_Statuses_RlPointTrackingStatus_hpp

#include <Kros/Aux/Graphics/Colors/Color.hpp>

#include "StatusSection.hpp"

namespace Kros::Sdk::Simulator::Viewers
{
	class SimulatorViewer;
}

namespace Kros::Sdk::Simulator::Mockups
{
	class RlPointTrackingService;
}

namespace Kros::Sdk::Simulator::Mockups::Statuses
{
	//! \brief Status section for controlling RlPointTrackingService.
	class RlPointTrackingStatus :
		public StatusSection
	{
		public:
			RlPointTrackingStatus(Viewers::SimulatorViewer *viewer);
			~RlPointTrackingStatus();
		private:
			std::shared_ptr<RlPointTrackingService> mService;
	};
}

#endif
