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

#ifndef Kros_Aux_X11_Protocol_Glx_MinorOpcode_hpp
#define Kros_Aux_X11_Protocol_Glx_MinorOpcode_hpp

#include <string>

namespace Kros::Aux::X11::Protocol::Glx
{
	enum class MinorOpcode :
		uint8_t
	{
		// Rendering
		Render						= 1,
		RenderLarge					= 2,

		// Context
		CreateContext				= 3,
		DestoryContext				= 4,
		MakeCurrent					= 5,
		IsDirect					= 6,

		// General
		QueryVersion				= 7,

		// ?
		WaitGl						= 8,
		WaitX						= 9,

		// ?
		CopyContext					= 10,
		SwapBuffers					= 11,
		UseXFont					= 12,
		CreateGlxPixmap				= 13,
		GetVisualConfigs			= 14,
		DestoryGlxPixmap			= 15,

		// Vendor
		VendorPrivate				= 16,
		VendorPrivateWithReply		= 17,

		// ?
		QueryExtensionsString		= 18,
		QueryServerString			= 19,
		ClientInfo					= 20,

		// GLX 1.3
		GetFBConfigs				= 21,
		CreatePixmap				= 22,
		DestroyPixmap				= 23,
		CreateNewContext			= 24,
		QueryContext				= 25,
		MakeContextCurrent			= 26,
		CreatePbuffer				= 27,
		DestroyPbuffer				= 28,
		GetDrawableAttributes		= 29,
		ChangeDrawableAttributes	= 30,
		CreateWindow				= 31,
		DeleteWindow				= 32,

		// GLX ARB
		SetClientInfoARB			= 33,
		CreateContextAttribsARB		= 34,
		SetClientInfo2ARB			= 35,

		// TODO: Finish
	};

	std::string to_string(MinorOpcode obj);
}

#endif
