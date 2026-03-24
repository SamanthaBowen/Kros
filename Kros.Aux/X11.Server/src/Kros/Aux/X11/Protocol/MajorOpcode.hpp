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

#ifndef Kros_Aux_X11_Protocol_MajorOpcode_hpp
#define Kros_Aux_X11_Protocol_MajorOpcode_hpp

#include <string>

namespace Kros::Aux::X11::Protocol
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

		// Pointer 0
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

		// Grabish?
		AllowEvents				= 35,
		GrabServer				= 36,
		UngrabServer			= 37,

		// Pointer 1
		QueryPointer			= 38,
		GetMotionEvents			= 39,

		// Display Windows
		TranslateCoordinates	= 40,

		// Pointer 2
		WarpPointer				= 41,

		// Input Focus
		SetInputFocus			= 42,
		GetInputFocus			= 43,

		// Keyboard
		QueryKeymap				= 44,

		// Fonts
		OpenFont				= 45,
		CloseFont				= 46,
		QueryFont				= 47,
		QueryTextExtents		= 48,
		ListFonts				= 49,
		ListFontsWithInfo		= 50,
		SetFontPath				= 51,
		GetFontPath				= 52,

		// Pixmaps
		CreatePixmap			= 53,
		FreePixmap				= 54,

		// GCs (Graphics Context)
		CreateGC				= 55,
		ChangeGC				= 56,
		CopyGC					= 57,
		SetDashes				= 58,
		SetClipRectangles		= 59,
		FreeGC					= 60,

		// Drawables
		ClearArea				= 61,
		CopyArea				= 62,
		CopyPlane				= 63,
		PolyPoint				= 64,
		PolyLine				= 65,
		PolySegment				= 66,
		PolyRectangle			= 67,
		PolyArc					= 68,
		FillPoly				= 69,
		PolyFillRectangle		= 70,
		PolyFillArc				= 71,
		PutImage				= 72,
		GetImage				= 73,
		PolyText8				= 74,
		PolyText16				= 75,
		ImageText8				= 76,
		ImageText16				= 77,

		// Colormaps
		CreateColormap			= 78,
		FreeColormap			= 79,
		CopyColormapAndFree		= 80,
		InstallColormap			= 81,
		UninstallColormap		= 82,
		ListInstalledColormaps	= 83,
		AllocColor				= 84,
		AllocNamedColor			= 85,
		AllocColorCells			= 86,
		AllocColorPlanes		= 87,
		FreeColors				= 88,
		StoreColors				= 89,
		StoreNamedColor			= 90,
		QueryColors				= 91,
		LookupColor				= 92,

		// TODO: Finish

		QueryExtension			= 98,

		NoOperation				= 127,
	};

	inline constexpr MajorOpcode FirstExtensionMajorOpcode = MajorOpcode(128);

	std::string to_string(MajorOpcode obj);
}

#endif
