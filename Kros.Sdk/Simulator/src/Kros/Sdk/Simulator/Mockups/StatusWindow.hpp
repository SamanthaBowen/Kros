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

#ifndef Kros_Sdk_Simulator_Mockups_StatusWindow_hpp
#define Kros_Sdk_Simulator_Mockups_StatusWindow_hpp

#include "MinimalWindow.hpp"
#include "Statuses/ClockStatus.hpp"
#include "Statuses/MediaControlStatus.hpp"
#include "Statuses/FramerateStatus.hpp"

namespace Kros::Sdk::Simulator::Viewers
{
	class SimulatorViewer;
}

namespace Kros::Sdk::Simulator::Mockups
{
	//! \brief The Window that serves a similar role as the traditional desktop's "notification bar" or status bar.
	class StatusWindow :
		public MinimalWindow
	{
		public:
			StatusWindow(Viewers::SimulatorViewer *viewer);
		private:
			std::unique_ptr<XrUi::Widgets::Containers::LinearContainer> mStatusesContainer;
			std::unique_ptr<Statuses::ClockStatus> mClock;
			std::unique_ptr<Statuses::MediaControlStatus> mMediaControl;
			std::unique_ptr<Statuses::FramerateStatus> mFramerate;
	};
}

#endif
