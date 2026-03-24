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

#include "GraphicsContext.hpp"

#include <initializer_list>

#include "Kros/Aux/X11/Server.hpp"
#include "Kros/Aux/X11/LowProtocol/BlobReader.hpp"
#include "Kros/Aux/X11/LowProtocol/BlobWriter.hpp"

using namespace std;
using namespace Kros::Aux::X11;
using namespace Kros::Aux::X11::detail;
using namespace Kros::Aux::X11::LowProtocol;

namespace
{
	template <typename T>
	void Read32(BlobReader &reader, T &in)
	{
		if constexpr(sizeof(T) == sizeof(uint32_t))
			reader.Read((uint32_t&)(in));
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
		writer.Write(uint32_t(out));
	}

	template <typename T>
	void Write32(BlobWriter &writer, const optional<T> &out)
	{
		Write32(writer, *out);
	}
}

// TODO: TryRead
void GraphicsContextOptions::Read(Server &server, BlobReader &reader, GraphicsContextOptions &in)
{
	in = GraphicsContextOptions();

	uint32_t mask;
	reader.Read(mask);

	if (mask & (1<<0))
		Read32(reader, in.Function);
	if (mask & (1<<1))
		Read32(reader, in.PlaneMask);
	if (mask & (1<<2))
		Read32(reader, in.Foreground);
	if (mask & (1<<3))
		Read32(reader, in.Background);
	if (mask & (1<<4))
		Read32(reader, in.LineThickness);
	if (mask & (1<<5))
		Read32(reader, in.LineStyle);
	if (mask & (1<<6))
		Read32(reader, in.CapStyle);
	if (mask & (1<<7))
		Read32(reader, in.JoinStyle);
	if (mask & (1<<8))
		Read32(reader, in.FillStyle);
	if (mask & (1<<9))
		Read32(reader, in.FillRule);
	if (mask & (1<<10))
	{
		uint32_t id;
		Read32(reader, id);
		in.Tile = server.GetPixmap(id);
	}
	if (mask & (1<<11))
	{
		uint32_t id;
		Read32(reader, id);
		in.Stipple = server.GetPixmap(id);
	}
	if (mask & (1<<12))
		Read32(reader, in.TileStippleOriginX);
	if (mask & (1<<13))
		Read32(reader, in.TileStippleOriginY);
	if (mask & (1<<14))
	{
		uint32_t id;
		Read32(reader, id);
		in.Font = server.GetFont(id);
	}
	if (mask & (1<<15))
		Read32(reader, in.SubwindowMode);
	if (mask & (1<<16))
		Read32(reader, in.GenerateExposures);
	if (mask & (1<<17))
		Read32(reader, in.ClipOriginX);
	if (mask & (1<<18))
		Read32(reader, in.ClipOriginY);
	if (mask & (1<<19))
	{
		uint32_t id;
		Read32(reader, id);
		in.ClipMask = server.GetPixmap(id);
	}
	if (mask & (1<<20))
		Read32(reader, in.DashOffset);
	if (mask & (1<<21))
		Read32(reader, in.Dashes);
	if (mask & (1<<22))
		Read32(reader, in.ArcFillMode);
}

void GraphicsContextOptions::Write(BlobWriter &writer) const
{
	uint32_t mask = 0;

	if (Function)
		mask |= (1<<0);
	if (PlaneMask)
		mask |= (1<<1);
	if (Foreground)
		mask |= (1<<2);
	if (Background)
		mask |= (1<<3);
	if (LineThickness)
		mask |= (1<<4);
	if (LineStyle)
		mask |= (1<<5);
	if (CapStyle)
		mask |= (1<<6);
	if (JoinStyle)
		mask |= (1<<7);
	if (FillStyle)
		mask |= (1<<8);
	if (FillRule)
		mask |= (1<<9);
	if (Tile)
		mask |= (1<<10);
	if (Stipple)
		mask |= (1<<11);
	if (TileStippleOriginX)
		mask |= (1<<12);
	if (TileStippleOriginY)
		mask |= (1<<13);
	if (Font)
		mask |= (1<<14);
	if (SubwindowMode)
		mask |= (1<<15);
	if (GenerateExposures)
		mask |= (1<<16);
	if (ClipOriginX)
		mask |= (1<<17);
	if (ClipOriginY)
		mask |= (1<<18);
	if (ClipMask)
		mask |= (1<<19);
	if (DashOffset)
		mask |= (1<<20);
	if (Dashes)
		mask |= (1<<21);
	if (ArcFillMode)
		mask |= (1<<22);

	writer.Write(mask);

	if (mask & (1<<0))
		Write32(writer, Function);
	if (mask & (1<<1))
		Write32(writer, PlaneMask);
	if (mask & (1<<2))
		Write32(writer, Foreground);
	if (mask & (1<<3))
		Write32(writer, Background);
	if (mask & (1<<4))
		Write32(writer, LineThickness);
	if (mask & (1<<5))
		Write32(writer, LineStyle);
	if (mask & (1<<6))
		Write32(writer, CapStyle);
	if (mask & (1<<7))
		Write32(writer, JoinStyle);
	if (mask & (1<<8))
		Write32(writer, FillStyle);
	if (mask & (1<<9))
		Write32(writer, FillRule);
	if (mask & (1<<10))
		Write32(writer, (*Tile) ? (*Tile)->GetId() : 0);
	if (mask & (1<<11))
		Write32(writer, (*Stipple) ? (*Stipple)->GetId() : 0);
	if (mask & (1<<12))
		Write32(writer, TileStippleOriginX);
	if (mask & (1<<13))
		Write32(writer, TileStippleOriginY);
	if (mask & (1<<14))
		Write32(writer, (*Font) ? (*Font)->GetId() : 0);
	if (mask & (1<<15))
		Write32(writer, SubwindowMode);
	if (mask & (1<<16))
		Write32(writer, GenerateExposures);
	if (mask & (1<<17))
		Write32(writer, ClipOriginX);
	if (mask & (1<<18))
		Write32(writer, ClipOriginY);
	if (mask & (1<<19))
		Write32(writer, (*ClipMask) ? (*ClipMask)->GetId() : 0);
	if (mask & (1<<20))
		Write32(writer, DashOffset);
	if (mask & (1<<21))
		Write32(writer, Dashes);
	if (mask & (1<<22))
		Write32(writer, ArcFillMode);
}

namespace
{
	constexpr initializer_list<uint8_t> DesimplifyDashes(uint8_t dashesSimple)
	{
		return { dashesSimple, dashesSimple };
	}
}

GraphicsContext::GraphicsContext(uint32_t id, Drawable *drawable, const GraphicsContextOptions &options) :
	Fontable(id),
	mDrawable(drawable),
	mFunction(options.Function.value_or(GraphicsFunction::Copy)),
	mPlaneMask(options.PlaneMask.value_or(PixelMask::All)),
	mForeground(options.Foreground.value_or(Pixel(0))),
	mBackground(options.Background.value_or(Pixel(1))),
	mLineThickness(options.LineThickness.value_or(0)),
	mLineStyle(options.LineStyle.value_or(LineStyle::Solid)),
	mCapStyle(options.CapStyle.value_or(CapStyle::Butt)),
	mJoinStyle(options.JoinStyle.value_or(JoinStyle::Miter)),
	mFillStyle(options.FillStyle.value_or(FillStyle::Solid)),
	mFillRule(options.FillRule.value_or(FillRule::EvenOdd)),
	mArcFillMode(options.ArcFillMode.value_or(ArcFillMode::PieSlice)),

	// TODO: Obtain correct default Pixmaps
	mTile(options.Tile.value_or(nullptr)),
	mStipple(options.Stipple.value_or(nullptr)),

	mTileStippleOrigin
	(
		options.TileStippleOriginX.value_or(0),
		options.TileStippleOriginY.value_or(0)
	),

	// TODO: Obtain correct default font.
	mFont(options.Font.value_or(nullptr)),

	mSubwindowMode(options.SubwindowMode.value_or(SubwindowMode::ClipByChildren)),
	mGenerateExposures(options.GenerateExposures.value_or(true)),
	mClipOrigin
	(
		options.ClipOriginX.value_or(0),
		options.ClipOriginY.value_or(0)
	),

	// TODO: This is actually supposed to be null, so this comment should be deleted when the previous ones are too.
	mClipMask(options.ClipMask.value_or(nullptr)),
	mDashOffset(options.DashOffset.value_or(0)),
	mDashes(DesimplifyDashes(options.Dashes.value_or(4)))
{
}
