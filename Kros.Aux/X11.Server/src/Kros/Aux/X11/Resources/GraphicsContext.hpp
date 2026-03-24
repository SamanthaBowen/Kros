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

#ifndef Kros_Aux_X11_GraphicsContext_hpp
#define Kros_Aux_X11_GraphicsContext_hpp

#include <optional>
#include <vector>

#include "Kros/Aux/X11/Point.hpp"
#include "Kros/Aux/X11/detail/Pixel.hpp"
#include "Kros/Aux/X11/detail/PixelMask.hpp"

#include "Drawable.hpp"
#include "Font.hpp"
#include "Fontable.hpp"
#include "GraphicsEnums.hpp"
#include "Pixmap.hpp"

namespace Kros::Aux::X11
{
	class Server;

	namespace detail
	{
		class ResourceManager;
	}

	namespace LowProtocol
	{
		class BlobReader;
		class BlobWriter;
	}

	struct GraphicsContextOptions
	{
		static void Read(Server &server, LowProtocol::BlobReader &BlobReader, GraphicsContextOptions &in);

		std::optional<GraphicsFunction> Function;
		std::optional<detail::PixelMask> PlaneMask;
		std::optional<detail::Pixel> Foreground;
		std::optional<detail::Pixel> Background;
		std::optional<uint16_t> LineThickness;
		std::optional<LineStyle> LineStyle;
		std::optional<CapStyle> CapStyle;
		std::optional<JoinStyle> JoinStyle;
		std::optional<FillStyle> FillStyle;
		std::optional<FillRule> FillRule;
		std::optional<Pixmap*> Tile;
		std::optional<Pixmap*> Stipple;
		std::optional<int16_t> TileStippleOriginX;
		std::optional<int16_t> TileStippleOriginY;
		std::optional<Font*> Font;
		std::optional<SubwindowMode> SubwindowMode;
		std::optional<bool> GenerateExposures;
		std::optional<int16_t> ClipOriginX;
		std::optional<int16_t> ClipOriginY;
		std::optional<Pixmap*> ClipMask;
		std::optional<uint16_t> DashOffset;
		std::optional<uint8_t> Dashes;
		std::optional<ArcFillMode> ArcFillMode;

		void Write(LowProtocol::BlobWriter &writer) const;
	};

	class GraphicsContext :
		public Fontable
	{
		friend detail::ResourceManager;

		public:
			// TODO: SetOptions(const GraphicsContextOptions &options);
		private:
			Drawable *mDrawable;
			GraphicsFunction mFunction;
			detail::PixelMask mPlaneMask;
			detail::Pixel mForeground;
			detail::Pixel mBackground;
			uint16_t mLineThickness;
			LineStyle mLineStyle;
			CapStyle mCapStyle;
			JoinStyle mJoinStyle;
			FillStyle mFillStyle;
			FillRule mFillRule;
			ArcFillMode mArcFillMode;
			Pixmap *mTile;
			Pixmap *mStipple;
			Point mTileStippleOrigin;
			Font* mFont;
			SubwindowMode mSubwindowMode;
			bool mGenerateExposures;
			Point mClipOrigin;
			Pixmap *mClipMask;
			uint16_t mDashOffset;
			std::vector<uint8_t> mDashes;

			GraphicsContext(uint32_t id, Drawable *drawable, const GraphicsContextOptions &options);
	};
}

#endif
