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

#ifndef Kros_Sdk_Simulator_Mockups_Statuses_ClockStatus_hpp
#define Kros_Sdk_Simulator_Mockups_Statuses_ClockStatus_hpp

#include <Kros/Aux/Graphics/Colors/Color.hpp>

#include <Kros/XrUi/Widgets/Containers/LinearContainer.hpp>
#include <Kros/XrUi/Widgets/Features/Label.hpp>

#include "StatusSection.hpp"

namespace Kros::Sdk::Simulator::Mockups::Statuses
{
	//! \brief Status section for displaying date and time.
	class ClockStatus :
		public StatusSection
	{
		public:
			ClockStatus();
		private:
			std::shared_ptr<XrUi::Sources::Source<std::chrono::system_clock::time_point>> mDatetimeSource;

			std::unique_ptr<XrUi::Widgets::Containers::LinearContainer> mContainer;
			std::unique_ptr<XrUi::Widgets::Features::Label> mTimeofdayLabel;
			std::unique_ptr<XrUi::Widgets::Features::Label> mDateLabel;

			boost::signals2::scoped_connection mDatetimeChangedConnection;
	};
}

#endif
