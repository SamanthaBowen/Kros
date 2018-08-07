#ifndef Unicorn_Aux_X11_Protocol_Xkb_MinorOpcode_hpp
#define Unicorn_Aux_X11_Protocol_Xkb_MinorOpcode_hpp

#include <string>

namespace Unicorn::Aux::X11::Protocol::Xkb
{
	enum class MinorOpcode :
		uint8_t
	{
		UseExtension	= 0,
		SelectEvents	= 1,
		// Opcode 2 is skipped.
		Bell			= 3,
		GetState		= 4,
		LatchLockState	= 5,
		GetControls		= 6,
		SetControls		= 7,
		// TODO: Finish
	};

	std::string to_string(MinorOpcode obj);
}

#endif
