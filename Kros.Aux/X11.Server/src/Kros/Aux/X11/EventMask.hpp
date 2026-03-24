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

#ifndef Kros_Aux_X11_EventMask_hpp
#define Kros_Aux_X11_EventMask_hpp

namespace Kros::Aux::X11
{
	enum class EventMask
	{
		NoEvent					= 0x0,
		KeyPress				= 0x1 <<  0,
		KeyRelease				= 0x1 <<  1,
		ButtonPress				= 0x1 <<  2,
		ButtonRelease			= 0x1 <<  3,
		EnterWindow				= 0x1 <<  4,
		LeaveWindow				= 0x1 <<  5,
		PointerMotion			= 0x1 <<  6,
		PointerMotionHint		= 0x1 <<  7,
		Button1Motion			= 0x1 <<  8,
		Button2Motion			= 0x1 <<  9,
		Button3Motion			= 0x1 << 10,
		Button4Motion			= 0x1 << 11,
		Button5Motion			= 0x1 << 12,
		ButtonMotion			= 0x1 << 13,
		KeymapState				= 0x1 << 14,
		Exposure				= 0x1 << 15,
		VisibilityChange		= 0x1 << 16,
		StructureNotify			= 0x1 << 17,
		ResizeRedirect			= 0x1 << 18,
		SubstructureResize		= 0x1 << 19,
		SubstructureRedirect	= 0x1 << 20,
		FocusChanged			= 0x1 << 21,
		PropertyChange			= 0x1 << 22,
		ColorMapChange			= 0x1 << 23,
		OwnerGrabButton			= 0x1 << 24,
	};

	inline constexpr EventMask EmptyEventMask = EventMask(0);
}

#endif
