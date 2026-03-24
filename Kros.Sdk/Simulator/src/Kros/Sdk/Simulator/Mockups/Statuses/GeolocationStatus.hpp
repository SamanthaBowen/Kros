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

#ifndef Kros_Sdk_Simulator_Mockups_Statuses_GeolocationStatus_hpp
#define Kros_Sdk_Simulator_Mockups_Statuses_GeolocationStatus_hpp

#include <Kros/Aux/Geolocation/Measurer.hpp>
#include <Kros/Aux/Graphics/Colors/Color.hpp>
#include <Kros/XrUi/Widgets/Containers/Grid2dContainer.hpp>

#include "StatusSection.hpp"

namespace Kros::Sdk::Simulator::Mockups::Statuses
{
	//! \brief Status section for displaying geolocation.
	class GeolocationStatus :
		public StatusSection
	{
		public:
			GeolocationStatus(std::shared_ptr<Aux::Geolocation::Measurer> geolocationMeasurer);
		private:
			std::shared_ptr<Aux::Geolocation::Measurer> mGeolocationMeasurer;
			std::unique_ptr<XrUi::Widgets::Containers::Grid2dContainer> mGrid;
	};
}

#endif
