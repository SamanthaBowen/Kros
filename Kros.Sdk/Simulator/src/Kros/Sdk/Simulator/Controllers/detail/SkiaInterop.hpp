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

#ifndef Kros_Sdk_Simulator_Controllers_detail_SkiaInterop_hpp
#define Kros_Sdk_Simulator_Controllers_detail_SkiaInterop_hpp

#include <stdexcept>
#include <include/core/SkCanvas.h>
#include <include/core/SkData.h>
#include <include/core/SkImage.h>

#include <Kros/Aux/Media/Video/Image.hpp>
#include <Kros/Aux/Media/Video/ImageFormat.hpp>
#include <Kros/Aux/Media/Video/PixelImageEncoding.hpp>

namespace Kros::Sdk::Simulator::Controllers::detail
{
	inline SkColorType ToSkia(Aux::Media::Video::PixelImageEncoding kros)
	{
		switch (kros)
		{
			case Aux::Media::Video::PixelImageEncoding::B8G8R8:
			case Aux::Media::Video::PixelImageEncoding::R8G8B8:
				throw std::invalid_argument("Pixel Image Encoding not supported by Skia.");

			case Aux::Media::Video::PixelImageEncoding::B8G8R8A8:
				return SkColorType::kBGRA_8888_SkColorType;
			case Aux::Media::Video::PixelImageEncoding::R8G8B8A8:
				return SkColorType::kRGBA_8888_SkColorType;
			case Aux::Media::Video::PixelImageEncoding::A8R8G8B8:
				throw std::invalid_argument("Pixel Image Encoding not supported by Skia.");
		}
	}

	inline SkColorType ToSkia(Aux::Media::Video::ImageEncoding kros)
	{
		if (const auto pixelImageEncoding = Aux::Media::Video::PixelImageEncodingInfo::TryGet(kros))
			return ToSkia(Aux::Media::Video::PixelImageEncoding(*pixelImageEncoding));
		else
			throw std::invalid_argument("Image Encoding not supported by Skia.");
	}

	inline SkAlphaType ToSkia(Aux::Media::Video::AlphaBlending kros)
	{
		switch (kros)
		{
			case Aux::Media::Video::AlphaBlending::Unspecified:
				// Skia should be able to handle this in cases where alpha blending is "Unspecified" because there's no alpha channel.
				return SkAlphaType::kUnknown_SkAlphaType;
			case Aux::Media::Video::AlphaBlending::Straight:
				return SkAlphaType::kUnpremul_SkAlphaType;
			case Aux::Media::Video::AlphaBlending::Premultiplied:
				return SkAlphaType::kPremul_SkAlphaType;
		}
	}

	inline sk_sp<SkColorSpace> ToSkia(const std::shared_ptr<const Aux::Graphics::Colors::IccProfile> &kros)
	{
		skcms_ICCProfile skiaIcc;
		const auto &data = kros->GetData();

		skcms_Parse(data.data(), data.size(), &skiaIcc);
		return SkColorSpace::Make(skiaIcc);
	}

	inline SkImageInfo ToSkia(const Aux::Media::Video::ImageFormat &kros)
	{
		SkImageInfo skia;

		skia = skia.makeWH(kros.GetWidth(), kros.GetHeight());
		skia = skia.makeAlphaType(ToSkia(kros.GetAlphaBlending()));
		skia = skia.makeColorType(ToSkia(kros.GetEncoding()));
		skia = skia.makeColorSpace(ToSkia(kros.GetColorspace()));

		return skia;
	}

	inline sk_sp<SkData> ToSkiaData(const Aux::Media::Buffer &kros)
	{
		return SkData::MakeWithoutCopy(kros.data(), kros.size());
	}

	inline sk_sp<SkImage> ToSkiaImage(const Aux::Media::Video::Image &kros)
	{
		const auto &format = kros.GetFormat();

		return
			SkImage::MakeRasterData
			(
				ToSkia(format),
				ToSkiaData(kros.GetPlane(0).Buffer),
				format.GetPlane(0).RowDataSize.value()
			);
	}

	inline std::unique_ptr<SkCanvas> MakeSkiaCanvas(Aux::Media::Video::Image *kros)
	{
		const auto &format = kros->GetFormat();
		
		return
			SkCanvas::MakeRasterDirect
			(
				ToSkia(format),
				kros->GetPlane(0).Buffer.data(),
				format.GetPlane(0).RowDataSize.value()
			);
	}
}

#endif
