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

#include "GlyphRasterization.hpp"
#include "detail/GlyphRasterizationImpl.hpp"

#include <freetype/ftsizes.h>

#include <Kros/Aux/Graphics/Colors/Rgb.hpp>
#include <Kros/Aux/Graphics/Colors/Bgr.hpp>
#include <Kros/Aux/Media/Video/PixelImageEncoding.hpp>

#include "detail/FontFaceImpl.hpp"
#include "detail/FontRasterizationImpl.hpp"

using namespace std;
using namespace boost::qvm;
using namespace Kros::Utils;
using namespace Kros::Aux::Graphics::Colors;
using namespace Kros::Aux::Media::Video;

using namespace Kros::XrUi::Scenes;
using namespace Kros::XrUi::Scenes::Fonts;
using namespace Kros::XrUi::Scenes::Fonts::detail;

namespace
{
	void ThrowFreetypeError(FT_Error error)
	{
		switch (error)
		{
			case FT_Err_Ok:
				return;
			case FT_Err_Invalid_Argument:
				throw invalid_argument("FreeType");
			default:
				throw logic_error("Internal Kros Error: Unknown FreeType error.");
		}
	}
}

GlyphRasterizationImpl::GlyphRasterizationImpl(class FontRasterization fontRasterization, uint32_t index)
{
	const auto& ftFace = fontRasterization.GetFont().GetFace().mImpl->Freetype;

	FT_Activate_Size(fontRasterization.mImpl->FreetypeSize);
	FT_Load_Glyph(ftFace, index, FT_LOAD_RENDER | FT_LOAD_COLOR);
	
	FT_Glyph ftGlyph;
	
	FT_Get_Glyph(ftFace->glyph, &ftGlyph);

	if (ftGlyph->format != FT_GLYPH_FORMAT_BITMAP)
	{
		FT_Done_Glyph(ftGlyph);
		throw logic_error("Internal Kros Error: FreeType didn't render to bitmap like it was supposed to.");
	}
	else
		Freetype = (FT_BitmapGlyph)ftGlyph;
}

GlyphRasterizationImpl::~GlyphRasterizationImpl()
{
	FT_Done_Glyph((FT_Glyph)Freetype);
}

GlyphRasterization::GlyphRasterization(FontRasterization fontRasterization, uint32_t index, GlyphRasterizationImpl* impl) :
	mFontRasterization(move(fontRasterization)),
	mIndex(index),
	mImpl(impl)
{
}

GlyphRasterization::~GlyphRasterization()
{
}

namespace
{
	const uint8_t* GetScanline(const FT_Bitmap& bitmap, size_t y)
	{
		const auto& buffer = bitmap.buffer;

		// Kros tries, though maybe not consistantly, to use Y+ as up.

		if (bitmap.pitch < 0)
		{
			const auto bufferStart = buffer + (bitmap.rows - 1) * -bitmap.pitch;
			return bufferStart + y*bitmap.pitch;
		}
		else
		{
			size_t v = bitmap.rows - 1 - y;
			return buffer + v*bitmap.pitch;
		}
	}

	Image2d GetMaskImageFromMono(const FT_Bitmap& bitmap)
	{
		size_t width = bitmap.width;
		Image2d result = Image2d(PixelImageEncoding::R8G8B8A8, width, bitmap.rows);

		auto view = result.GetPixelBuffer().GetView<Rgba<uint8_t>>();

		for (auto& pixel : view)
			pixel = Rgba<uint8_t>(0xFF, 0, 0, 0x80);

		for (size_t y = 0; y < bitmap.rows; ++y)
		{
			for (size_t x = 0; x < width; ++x)
			{
				const size_t u = x / 8;
				const size_t b = x % 8;

				if (GetScanline(bitmap, y)[u] & (1 << b))
					view[x + y * width] = Rgba<float>(1, 1, 1, 1);
				else
					view[x + y * width] = Rgba<float>(0, 0, 0, 0);
			}
		}

		return result;
	}

	Image2d GetMaskImageFromGray(const FT_Bitmap& bitmap)
	{
		size_t width = bitmap.width;
		Image2d result = Image2d(PixelImageEncoding::R8G8B8A8, width, bitmap.rows);

		auto view = result.GetPixelBuffer().GetView<Rgba<uint8_t>>();

		for (size_t y = 0; y < bitmap.rows; ++y)
		{
			for (size_t x = 0; x < width; ++x)
			{
				const auto value = float(GetScanline(bitmap, y)[x])/bitmap.num_grays;
				view[x + y * width] = Rgba<float>(1, 1, 1, value);
			}
		}

		return result;
	}

	Image2d GetColorImageFromBgra(const FT_Bitmap& bitmap)
	{
		size_t width = bitmap.width;
		Image2d result = Image2d(PixelImageEncoding::R8G8B8A8, width, bitmap.rows);

		auto view = result.GetPixelBuffer().GetView<Rgba<uint8_t>>();
		const auto scale = double(0xFF);

		for (size_t y = 0; y < bitmap.rows; ++y)
		{
			const auto scanline = GetScanline(bitmap, y);

			for (size_t x = 0; x < width; ++x)
			{
				view[x + y * width] =
					Bgra<uint8_t>
					{
						scanline[x*4 + 0],
						scanline[x*4 + 1],
						scanline[x*4 + 2],
						scanline[x*4 + 3]
					};
			}
		}

		return result;
	}
}

vec<size_t, 2> GlyphRasterization::GetSize() const
{
	return
		{
			mImpl->Freetype->bitmap.width,
			mImpl->Freetype->bitmap.rows
		};
}

Image2d GlyphRasterization::GetImage() const
{
	const auto& bitmap = mImpl->Freetype->bitmap;

	switch (bitmap.pixel_mode)
	{
		case FT_PIXEL_MODE_NONE:
			throw logic_error("Internal Kros Error: FreeType pixel mode is None");
		case FT_PIXEL_MODE_MONO:
			return GetMaskImageFromMono(bitmap);
		case FT_PIXEL_MODE_GRAY:
			return GetMaskImageFromGray(bitmap);
		case FT_PIXEL_MODE_GRAY2:
		case FT_PIXEL_MODE_GRAY4:
			throw logic_error("Internal Kros Error: Weird-bit grayscale FreeType pixel modes not yet implemented.");
		case FT_PIXEL_MODE_LCD:
		case FT_PIXEL_MODE_LCD_V:
			throw logic_error("Internal Kros Error: Weird LCD skewed FreeType pixel modes not yet implemented.");
		case FT_PIXEL_MODE_BGRA:
			return GetColorImageFromBgra(bitmap);
		case FT_PIXEL_MODE_MAX:
			throw logic_error("Internal Kros Error: Invalid FreeType pixel mode.");
	}

	throw logic_error("Internal Kros Error: Invalid FreeType pixel mode.");
}
