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

#ifndef Kros_Aux_X11_WindowOptions_hpp
#define Kros_Aux_X11_WindowOptions_hpp

#include <optional>

#include "Kros/Aux/X11/BackingStoreCondition.hpp"
#include "Kros/Aux/X11/EventMask.hpp"
#include "Kros/Aux/X11/Gravity.hpp"
#include "Kros/Aux/X11/detail/Option.hpp"
#include "Kros/Aux/X11/detail/Pixel.hpp"
#include "Kros/Aux/X11/detail/PixelMask.hpp"

#include "Colormap.hpp"
#include "Cursor.hpp"
#include "Pixmap.hpp"

namespace Kros::Aux::X11
{
	class Server;

	namespace LowProtocol
	{
		class BlobReader;
		class BlobWriter;
	}

	enum class BackgroundPixmapAlternative :
		uint32_t
	{
		None			= 0,
		ParentRelative	= 1,
	};

	enum class BorderPixmapAlternative :
		uint32_t
	{
		CopyFromParent	= 0,
	};

	enum class ColormapAlternative :
		uint32_t
	{
		CopyFromParent	= 0,
	};

	using BackgroundPixmapOption =
		detail::Option<Pixmap*, BackgroundPixmapAlternative>;

	using BorderPixmapOption =
		detail::Option<Pixmap*, BorderPixmapAlternative>;

	using ColormapOption =
		detail::Option<Colormap*, ColormapAlternative>;

	struct WindowOptions
	{
		// TODO: Change to TryRead
		static void Read(Server &server, LowProtocol::BlobReader &reader, WindowOptions &in);

		BackgroundPixmapOption BackgroundPixmap;
		std::optional<detail::Pixel> BackgroundPixel;
		BorderPixmapOption BorderPixmap;
		std::optional<detail::Pixel> BorderPixel;
		std::optional<Gravity> ContentGravity;
		std::optional<Gravity> WindowGravity;
		std::optional<BackingStoreCondition> BackingStoreCondition;
		std::optional<detail::PixelMask> BackingPlanes;
		std::optional<detail::Pixel> BackingPixel;
		std::optional<bool> OverrideRedirect;
		std::optional<bool> SavesUnder;
		std::optional<enum EventMask> EventMask;
		std::optional<enum EventMask> DoNotPropagateMask;
		ColormapOption Colormap;
		std::optional<Cursor*> Cursor;

		void Write(LowProtocol::BlobWriter &writer) const;
	};
}

#endif
