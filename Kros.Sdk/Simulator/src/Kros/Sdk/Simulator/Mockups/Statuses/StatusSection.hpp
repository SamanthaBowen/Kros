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

#ifndef Kros_Sdk_Simulator_Mockups_Statuses_StatusSection_hpp
#define Kros_Sdk_Simulator_Mockups_Statuses_StatusSection_hpp

#include <Kros/Aux/Graphics/Colors/Color.hpp>

#include <Kros/XrUi/Widgets/Section.hpp>

namespace Kros::Sdk::Simulator::Mockups::Statuses
{
	//! \brief Section in StatusWindow for monitoring system status or controlling a service.
	class StatusSection :
		public XrUi::Widgets::Section
	{
		public:
			StatusSection(Utils::Text::utf8 name, const Aux::Graphics::Colors::Color &color);
	};
}

#endif
