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

#ifndef Kros_Sdk_Simulator_Controllers_detail_MediapipeInterop_hpp
#define Kros_Sdk_Simulator_Controllers_detail_MediapipeInterop_hpp

#include <opencv2/core.hpp>
#include <mediapipe/framework/formats/image.h>
#include <Kros/Aux/Media/Video/ImageEncoding.hpp>
#include <Kros/Aux/Media/Video/OpencvInterop.hpp>

namespace Kros::Sdk::Simulator::Controllers::detail
{
	inline mediapipe::ImageFormat::Format ToMediapipe(Kros::Aux::Media::Video::PixelImageEncoding imageEncoding)
	{
		switch (imageEncoding)
		{
			// RGB Pixel Formats
			case Kros::Aux::Media::Video::PixelImageEncoding::B8G8R8:
				throw std::logic_error("MediaPipe does not seem to support the BGR image format.");
			case Kros::Aux::Media::Video::PixelImageEncoding::R8G8B8:
				return mediapipe::ImageFormat::SRGB;
			// RGBA Pixel Formats
			case Kros::Aux::Media::Video::PixelImageEncoding::B8G8R8A8:
				return mediapipe::ImageFormat::SBGRA;
			case Kros::Aux::Media::Video::PixelImageEncoding::R8G8B8A8:
				return mediapipe::ImageFormat::SRGBA;
			case Kros::Aux::Media::Video::PixelImageEncoding::A8R8G8B8:
				throw std::logic_error("MediaPipe does not seem to support the ARGB image format.");
		}
	}

	inline std::unique_ptr<mediapipe::ImageFrame> ToMediapipe(Kros::Aux::Media::Video::Image &&image)
	{
		if (image.GetPlaneCount() == 1)
		{
			const auto &format = image.GetFormat();

			if (const auto encoding = Kros::Aux::Media::Video::PixelImageEncodingInfo::TryGet(format.GetEncoding()))
			{
				// Flip because for some reason Mediapipe expects a flipped image. Maybe it's a different coordinate convention?
				{
					const auto ocvMat = ToOpencvMat(image, 0);

					cv::flip(ocvMat, ocvMat, 1);
				}

				Kros::Aux::Media::Buffer *planeBuffer = new Kros::Aux::Media::Buffer(std::move(image.GetPlane(0).Buffer));
				uint8_t *planePixelData = (uint8_t *)(planeBuffer->data());

				return
					std::make_unique<mediapipe::ImageFrame>
					(
						ToMediapipe(*encoding),
						format.GetWidth(),
						format.GetHeight(),
						format.GetWidth() * encoding->GetPixelDataSize(),
						planePixelData,
						[planeBuffer] (auto) { delete planeBuffer; }
					);
			}
			else
				throw std::logic_error("Internal Kros Error: This operation only supports pixel image encodings like RGBA.");
		}
		else
			throw std::logic_error("Internal Kros Error: Multiplane Images not supported for this operation.");
	}
}

#endif
