#ifndef Unicorn_Aux_X11_MajorOpcode_hpp
#define Unicorn_Aux_X11_MajorOpcode_hpp

#include <string>

namespace Unicorn
{
namespace Aux
{
namespace X11
{
	enum class MajorOpcode :
		uint8_t
	{
		// Window/Drawable
		CreateWindow			= 1,
		ChangeWindowAttributes	= 2,
		GetWindowAttributes		= 3,
		DestroyWindow			= 4,
		DestroySubwindows		= 5,
		ChangeSaveSet			= 6,
		ReparentWindow			= 7,
		MapWindow				= 8,
		MapSubwindows			= 9,
		UnmapWindow				= 10,
		UnmapSubwindows			= 11,
		ConfigureWindow			= 12,
		CirculateWindow			= 13,
		GetGeometry				= 14,
		QueryTree				= 15,

		// Atom
		InternAtom				= 16,
		GetAtomName				= 17,

		// Window Properties
		ChangeProperty			= 18,
		DeleteProperty			= 19,
		GetProperty				= 20,
		ListProperties			= 21,

		// Selections
		SetSelectionOwner		= 22,
		GetSelectionOwner		= 23,
		ConvertSelection		= 24,

		// Events
		SendEvent				= 25,

		// Pointer
		GrabPointer				= 26,
		UngrabPointer			= 27,
		GrabButton				= 28,
		UngrabButton			= 29,
		ChangeActivePointerGrab	= 30,

		// Keyboard
		GrabKeyboard			= 31,
		UngrabKeyboard			= 32,
		GrabKey					= 33,
		UngrabKey				= 34,

		QueryExtension			= 98,

		NoOperation				= 127,
	};

	std::string to_string(MajorOpcode obj);
}
}
}

#endif
