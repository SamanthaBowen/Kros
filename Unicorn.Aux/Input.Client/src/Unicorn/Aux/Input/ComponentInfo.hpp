#ifndef Unicorn_Aux_Input_ComponentInfo_hpp
#define Unicorn_Aux_Input_ComponentInfo_hpp

#include <optional>

#include <Unicorn/Utils/Text/utf.hpp>
#include <OISKeyboard.h>

namespace Unicorn::Aux::Input
{
	// TODO: Move HidUsagePage and HidUsage to Aux.Hid?

	/*!
		\brief HID (Human Input Device) Usage Page or Category
	*/
	enum HidUsagePage :
		uint16_t
	{
		KeyboardKeypad	= 0x07,
		Consumer		= 0x0C,
	};

	/*!
		\brief Full HID (Human Input Device) Usage ID
	*/
	struct HidUsage
	{
		HidUsagePage Page;
		uint16_t Id;		//!< ID within Page

		constexpr HidUsage(HidUsagePage page, uint16_t id);
	};

	/*!
		\brief Component metadata.
	*/
	struct ComponentInfo
	{
		Utils::Text::utf8 Name;

		/*!
			\brief The corresponding HID (Human Input Device) Usage ID on either a generic device or a USA English keyboard.
		*/
		std::optional<HidUsage> EngUsaHidUsage;

		std::optional<OIS::KeyCode> OisKeyCode;	//!< Key code in OIS (Object oriented Input System)
	};

	inline constexpr HidUsage::HidUsage(HidUsagePage page, uint16_t id) :
		Page(page),
		Id(id)
	{
	}
}

#endif
