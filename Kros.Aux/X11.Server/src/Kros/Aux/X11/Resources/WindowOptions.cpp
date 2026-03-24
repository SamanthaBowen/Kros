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

#include "WindowOptions.hpp"

#include "Kros/Aux/X11/Server.hpp"
#include "Kros/Aux/X11/LowProtocol/BlobReader.hpp"
#include "Kros/Aux/X11/LowProtocol/BlobWriter.hpp"

using namespace std;
using namespace Kros::Aux::X11;
using namespace Kros::Aux::X11::LowProtocol;

namespace
{
	template <typename T>
	void Read32(BlobReader &reader, T &in)
	{
		if constexpr(sizeof(T) == sizeof(uint32_t))
		{
			if constexpr (is_enum_v<T>)
				reader.Read((uint32_t&)(in));
			else
				reader.Read(in);
		}
		else
		{
			uint32_t val;
			reader.Read(val);
			in = T(val);
		}
	}

	template <typename T>
	void Read32(BlobReader &reader, optional<T> &in)
	{
		in.emplace();
		Read32(reader, *in);
	}

	template <typename T>
	void Write32(BlobWriter &writer, T out)
	{
		if constexpr(sizeof(T) == sizeof(uint32_t))
		{
			if constexpr (is_enum_v<T>)
				writer.Write(uint32_t(out));
			else
				writer.Write(out);
		}
		else
			writer.Write(uint32_t(out));
	}

	template <typename T>
	void Write32(BlobWriter &writer, const optional<T> &out)
	{
		Write32(writer, *out);
	}
}

void WindowOptions::Read(Server &server, LowProtocol::BlobReader &reader, WindowOptions &in)
{
	in = WindowOptions();

	uint32_t mask;
	reader.Read(mask);

	if (mask & (1<<0))
	{
		uint32_t id;
		Read32(reader, id);

		switch (id)
		{
			case uint32_t(BackgroundPixmapAlternative::None):
			case uint32_t(BackgroundPixmapAlternative::ParentRelative):
				in.BackgroundPixmap = BackgroundPixmapAlternative(id);
				break;
			default:
				in.BackgroundPixmap = server.GetPixmap(id);
				break;
		}
	}
	if (mask & (1<<1))
		Read32(reader, in.BackgroundPixel);
	if (mask & (1<<2))
	{
		uint32_t id;
		Read32(reader, id);

		switch (id)
		{
			case uint32_t(BorderPixmapAlternative::CopyFromParent):
				in.BorderPixmap = BorderPixmapAlternative(id);
				break;
			default:
				in.BorderPixmap = server.GetPixmap(id);
				break;
		}
	}
	if (mask & (1<<3))
		Read32(reader, in.BorderPixel);
	if (mask & (1<<4))
		Read32(reader, in.ContentGravity);
	if (mask & (1<<5))
		Read32(reader, in.WindowGravity);
	if (mask & (1<<6))
		Read32(reader, in.BackingStoreCondition);
	if (mask & (1<<7))
		Read32(reader, in.BackingPlanes);
	if (mask & (1<<8))
		Read32(reader, in.BackingPixel);
	if (mask & (1<<9))
		Read32(reader, in.OverrideRedirect);
	if (mask & (1<<10))
		Read32(reader, in.SavesUnder);
	if (mask & (1<<11))
		Read32(reader, in.EventMask);
	if (mask & (1<<12))
		Read32(reader, in.DoNotPropagateMask);
	if (mask & (1<<13))
	{
		uint32_t id;
		Read32(reader, id);

		switch (id)
		{
			case uint32_t(ColormapAlternative::CopyFromParent):
				in.Colormap = ColormapAlternative(id);
				break;
			default:
				in.Colormap = server.GetColormap(id);
				break;
		}
	}
	if (mask & (1<<14))
	{
		uint32_t id;

		Read32(reader, id);
		in.Cursor = server.GetCursor(id);
	}
}

void WindowOptions::Write(LowProtocol::BlobWriter &writer) const
{
	uint32_t mask = 0;

	if (BackgroundPixmap)
		mask |= (1<<0);
	if (BackgroundPixel)
		mask |= (1<<1);
	if (BorderPixmap)
		mask |= (1<<2);
	if (BorderPixel)
		mask |= (1<<3);
	if (ContentGravity)
		mask |= (1<<4);
	if (WindowGravity)
		mask |= (1<<5);
	if (BackingStoreCondition)
		mask |= (1<<6);
	if (BackingPlanes)
		mask |= (1<<7);
	if (BackingPixel)
		mask |= (1<<8);
	if (OverrideRedirect)
		mask |= (1<<9);
	if (SavesUnder)
		mask |= (1<<10);
	if (EventMask)
		mask |= (1<<11);
	if (DoNotPropagateMask)
		mask |= (1<<12);
	if (Colormap)
		mask |= (1<<13);
	if (Cursor)
		mask |= (1<<14);

	writer.Write(mask);

	if (mask & (1<<0))
	{
		if (BackgroundPixmap.has_regular_value())
		{
			if (BackgroundPixmap.regular_value())
				Write32(writer, BackgroundPixmap.regular_value()->GetId());
			else
				Write32(writer, 0);
		}
		else
			Write32(writer, BackgroundPixmap.alt_value());
	}
	if (mask & (1<<1))
		Write32(writer, BackgroundPixel);
	if (mask & (1<<2))
	{
		if (BorderPixmap.has_regular_value())
		{
			if (BorderPixmap.regular_value())
				Write32(writer, BorderPixmap.regular_value()->GetId());
			else
				Write32(writer, 0);
		}
		else
			Write32(writer, BorderPixmap.alt_value());
	}
	if (mask & (1<<3))
		Write32(writer, BorderPixel);
	if (mask & (1<<4))
		Write32(writer, ContentGravity);
	if (mask & (1<<5))
		Write32(writer, WindowGravity);
	if (mask & (1<<6))
		Write32(writer, BackingStoreCondition);
	if (mask & (1<<7))
		Write32(writer, BackingPlanes);
	if (mask & (1<<8))
		Write32(writer, BackingPixel);
	if (mask & (1<<9))
		Write32(writer, OverrideRedirect);
	if (mask & (1<<10))
		Write32(writer, SavesUnder);
	if (mask & (1<<11))
		Write32(writer, EventMask);
	if (mask & (1<<12))
		Write32(writer, DoNotPropagateMask);
	if (mask & (1<<13))
	{
		if (Colormap.has_regular_value())
		{
			if (Colormap.regular_value())
				Write32(writer, Colormap.regular_value()->GetId());
			else
				Write32(writer, 0);
		}
		else
			Write32(writer, Colormap.alt_value());
	}
	if (mask & (1<<14))
		Write32(writer, *Cursor ? (*Cursor)->GetId() : 0);
}
