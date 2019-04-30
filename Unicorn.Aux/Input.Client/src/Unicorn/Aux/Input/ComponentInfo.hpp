#ifndef Unicorn_Aux_Input_ComponentInfo_hpp
#define Unicorn_Aux_Input_ComponentInfo_hpp

#include <optional>

#include <Unicorn/Utils/Text/utf.hpp>
#include <OISKeyboard.h>

namespace Unicorn::Aux::Input
{
	enum HidUsagePage :
		uint16_t
	{
		KeyboardKeypad	= 0x07,
		Consumer		= 0x0C,
	};

	struct HidUsage
	{
		HidUsagePage Page;
		uint16_t Id;

		constexpr HidUsage(HidUsagePage page, uint16_t id);
	};

	struct ComponentInfo
	{
		Utils::Text::utf8 Name;
		std::optional<HidUsage> EngUsaHidUsage;
		std::optional<OIS::KeyCode> OisKeyCode;
	};

	inline constexpr HidUsage::HidUsage(HidUsagePage page, uint16_t id) :
		Page(page),
		Id(id)
	{
	}
}

#endif
