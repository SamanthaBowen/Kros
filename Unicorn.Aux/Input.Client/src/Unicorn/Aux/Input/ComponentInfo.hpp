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
	};

	struct ComponentInfo
	{
		Utils::Text::utf8 Name;
		std::optional<HidUsage> EnUsHidUsage;
		std::optional<OIS::KeyCode> OisKeyCode;
	};
}

#endif
