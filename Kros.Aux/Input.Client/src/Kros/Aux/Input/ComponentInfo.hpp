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

#ifndef Kros_Aux_Input_ComponentInfo_hpp
#define Kros_Aux_Input_ComponentInfo_hpp

#include <optional>

#include <Kros/Utils/Text/utf.hpp>

namespace Kros::Aux::Input
{
	// TODO: Move HidUsagePage and HidUsage to Aux.Hid?

	//! \brief HID (Human Input Device) Usage Page or Category
	enum HidUsagePage :
		uint16_t
	{
		KeyboardKeypad	= 0x07,
		Consumer		= 0x0C,
	};

	//! \brief Full HID (Human Input Device) Usage ID
	struct HidUsage
	{
		HidUsagePage Page;
		uint16_t Id;		//!< ID within Page

		constexpr HidUsage(HidUsagePage page, uint16_t id);
	};

	//! \brief Component metadata.
	struct ComponentInfo
	{
		Utils::Text::utf8 Name;

		//! \brief The corresponding HID (Human Input Device) Usage ID on either a generic device or a USA English keyboard.
		std::optional<HidUsage> EngUsaHidUsage;
	};

	inline constexpr HidUsage::HidUsage(HidUsagePage page, uint16_t id) :
		Page(page),
		Id(id)
	{
	}
}

#endif
