#ifndef Unicorn_Aux_X11_Protocol_ResponseType_hpp
#define Unicorn_Aux_X11_Protocol_ResponseType_hpp

#include <string>

namespace Unicorn::Aux::X11::Protocol
{
	enum class ResponseType :
		uint8_t
	{
		Error = 0,
		Reply = 1,
		KeyPress = 2,
		KeyRelease = 3,
		ButtonPress = 4,
		ButtonRelease = 5,
		MotionNotify = 6,
		EnterNotify = 7,
		LeaveNotify = 8,
		FocusIn = 9,
		FocusOut = 10,
		KeymapNotify = 11,
		Expose = 12,
		GraphicsExposure = 13,
		NoExposure = 14,
		VisibilityNotify = 15,
		CreateNotify = 16,
		DestroyNotify = 17,
		UnmapNotify = 18,
		MapNotify = 19,
		MapRequest = 20,
		ReparentNotify = 21,
		ConfigureNotify = 22,
		ConfigureRequest = 23,
		GravityNotify = 24,
		ResizeRequest = 25,
		CirculateNotify = 26,
		CirculateRequest = 27,
		PropertyNotify = 28,
		SelectionClear = 29,
		SelectionRequest = 30,
		SelectionNotify = 31,
		ColormapNotify = 32,
		ClientMessage = 33,
		MappingNotify = 34,
		GeGeneric = 35,
	};
	
	inline constexpr ResponseType FirstExtensionEventCode = ResponseType(64);

	std::string to_string(ResponseType obj);
}

#endif
