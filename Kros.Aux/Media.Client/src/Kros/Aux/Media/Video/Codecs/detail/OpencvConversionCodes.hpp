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

#ifndef Kros_Aux_Media_Video_Codecs_detail_OpencvConversionCodes_hpp
#define Kros_Aux_Media_Video_Codecs_detail_OpencvConversionCodes_hpp

#include <optional>

#include <Kros/Aux/Media/Video/ImageEncoding.hpp>
#include <opencv2/imgproc.hpp>

namespace Kros::Aux::Media::Video::Codecs::detail
{
	// TODO: OpenCV has Alpha Blending conversions between straight and premultiplied.

	std::optional<int> TryGetOpencvConversionCodeFromB8G8R8(ImageEncoding outEncoding)
	{
		switch (outEncoding)
		{
			case ImageEncoding::B8G8R8:
				// Identity Conversion
				return std::nullopt;
				break;
			case ImageEncoding::R8G8B8:
				return cv::COLOR_BGR2RGB;
				break;
			case ImageEncoding::B8G8R8A8:
				return cv::COLOR_BGR2BGRA;
				break;
			case ImageEncoding::R8G8B8A8:
				return cv::COLOR_BGR2RGBA;
				break;
			case ImageEncoding::A8R8G8B8:
				// OpenCV does not seem to have conversion codes for prefixing Alpha channel.
				return std::nullopt;
			case ImageEncoding::UYVY:
			case ImageEncoding::YUYV:
				// OpenCV does not seem to have conversion codes for converting to YUV 4:2:2.
				return std::nullopt;
				break;
			case ImageEncoding::Jpeg:
			case ImageEncoding::Mjpeg:
				// OpenCV does not seem to have conversion codes for converting to Jpeg or Mjpeg.
				return std::nullopt;
				break;
		}

		return std::nullopt;
	}

	std::optional<int> TryGetOpencvConversionCodeFromR8G8B8(ImageEncoding outEncoding)
	{
		switch (outEncoding)
		{
			case ImageEncoding::B8G8R8:
				return cv::COLOR_RGB2BGR;
				break;
			case ImageEncoding::R8G8B8:
				// Identity Conversion
				return std::nullopt;
				break;
			case ImageEncoding::B8G8R8A8:
				return cv::COLOR_RGB2BGRA;
				break;
			case ImageEncoding::R8G8B8A8:
				return cv::COLOR_RGB2RGBA;
				break;
			case ImageEncoding::A8R8G8B8:
				// OpenCV does not seem to have conversion codes for prefixing Alpha channel.
				return std::nullopt;
			case ImageEncoding::UYVY:
			case ImageEncoding::YUYV:
				// OpenCV does not seem to have conversion codes for converting to YUV 4:2:2.
				return std::nullopt;
				break;
			case ImageEncoding::Jpeg:
			case ImageEncoding::Mjpeg:
				// OpenCV does not seem to have conversion codes for converting to Jpeg or Mjpeg.
				return std::nullopt;
				break;
		}

		return std::nullopt;
	}

	std::optional<int> TryGetOpencvConversionCodeFromB8G8R8A8(ImageEncoding outEncoding)
	{
		switch (outEncoding)
		{
			case ImageEncoding::B8G8R8:
				return cv::COLOR_BGRA2BGR;
				break;
			case ImageEncoding::R8G8B8:
				return cv::COLOR_BGRA2RGB;
				break;
			case ImageEncoding::B8G8R8A8:
				// Identity Conversion
				return std::nullopt;
				break;
			case ImageEncoding::R8G8B8A8:
				return cv::COLOR_BGRA2RGBA;
				break;
			case ImageEncoding::A8R8G8B8:
				// OpenCV does not seem to have conversion codes for prefixing Alpha channel.
				return std::nullopt;
			case ImageEncoding::UYVY:
			case ImageEncoding::YUYV:
				// OpenCV does not seem to have conversion codes for converting to YUV 4:2:2.
				return std::nullopt;
				break;
			case ImageEncoding::Jpeg:
			case ImageEncoding::Mjpeg:
				// OpenCV does not seem to have conversion codes for converting to Jpeg or Mjpeg.
				return std::nullopt;
				break;
		}

		return std::nullopt;
	}

	std::optional<int> TryGetOpencvConversionCodeFromR8G8B8A8(ImageEncoding outEncoding)
	{
		switch (outEncoding)
		{
			case ImageEncoding::B8G8R8:
				return cv::COLOR_RGBA2BGR;
				break;
			case ImageEncoding::R8G8B8:
				return cv::COLOR_RGBA2RGB;
				break;
			case ImageEncoding::B8G8R8A8:
				return cv::COLOR_RGBA2BGRA;
				break;
			case ImageEncoding::R8G8B8A8:
				// Identity Conversion
				return std::nullopt;
				break;
			case ImageEncoding::A8R8G8B8:
				// OpenCV does not seem to have conversion codes for prefixing Alpha channel.
				return std::nullopt;
			case ImageEncoding::UYVY:
			case ImageEncoding::YUYV:
				// OpenCV does not seem to have conversion codes for converting to YUV 4:2:2.
				return std::nullopt;
				break;
			case ImageEncoding::Jpeg:
			case ImageEncoding::Mjpeg:
				// OpenCV does not seem to have conversion codes for converting to Jpeg or Mjpeg.
				return std::nullopt;
				break;
		}

		return std::nullopt;
	}

	std::optional<int> TryGetOpencvConversionCodeFromUYVY(ImageEncoding outEncoding)
	{
		switch (outEncoding)
		{
			case ImageEncoding::B8G8R8:
				return cv::COLOR_YUV2BGR_UYVY;
				break;
			case ImageEncoding::R8G8B8:
				return cv::COLOR_YUV2RGB_UYVY;
				break;
			case ImageEncoding::B8G8R8A8:
				return cv::COLOR_YUV2BGRA_UYVY;
				break;
			case ImageEncoding::R8G8B8A8:
				return cv::COLOR_YUV2RGBA_UYVY;
				break;
			case ImageEncoding::A8R8G8B8:
				// OpenCV does not seem to have conversion codes for prefixing Alpha channel.
				return std::nullopt;
			case ImageEncoding::UYVY:
				// Identity Conversion
				return std::nullopt;
				break;
			case ImageEncoding::YUYV:
				// OpenCV does not seem to have conversion codes for converting to YUV 4:2:2.
				return std::nullopt;
				break;
			case ImageEncoding::Jpeg:
			case ImageEncoding::Mjpeg:
				// OpenCV does not seem to have conversion codes for converting to Jpeg or Mjpeg.
				return std::nullopt;
				break;
		}

		return std::nullopt;
	}

	std::optional<int> TryGetOpencvConversionCodeFromYUYV(ImageEncoding outEncoding)
	{
		switch (outEncoding)
		{
			case ImageEncoding::B8G8R8:
				return cv::COLOR_YUV2BGR_YUYV;
				break;
			case ImageEncoding::R8G8B8:
				return cv::COLOR_YUV2RGB_YUYV;
				break;
			case ImageEncoding::B8G8R8A8:
				return cv::COLOR_YUV2BGRA_YUYV;
				break;
			case ImageEncoding::R8G8B8A8:
				return cv::COLOR_YUV2RGBA_YUYV;
				break;
			case ImageEncoding::A8R8G8B8:
				// OpenCV does not seem to have conversion codes for prefixing Alpha channel.
				return std::nullopt;
			case ImageEncoding::UYVY:
				// OpenCV does not seem to have conversion codes for converting to YUV 4:2:2.
				return std::nullopt;
				break;
			case ImageEncoding::YUYV:
				// Identity Conversion
				return std::nullopt;
				break;
			case ImageEncoding::Jpeg:
			case ImageEncoding::Mjpeg:
				// OpenCV does not seem to have conversion codes for converting to Jpeg or Mjpeg.
				return std::nullopt;
				break;
		}

		return std::nullopt;
	}

	std::optional<int> TryGetOpencvConversionCode(ImageEncoding inEncoding, ImageEncoding outEncoding)
	{
		switch (inEncoding)
		{
			case ImageEncoding::B8G8R8:
				return TryGetOpencvConversionCodeFromB8G8R8(outEncoding);
				break;
			case ImageEncoding::R8G8B8:
				return TryGetOpencvConversionCodeFromR8G8B8(outEncoding);
				break;
			case ImageEncoding::B8G8R8A8:
				return TryGetOpencvConversionCodeFromB8G8R8A8(outEncoding);
				break;
			case ImageEncoding::R8G8B8A8:
				return TryGetOpencvConversionCodeFromR8G8B8A8(outEncoding);
				break;
			case ImageEncoding::A8R8G8B8:
				// OpenCV does not seem to have conversion codes for removing Alpha channel prefix.
				return std::nullopt;
			case ImageEncoding::UYVY:
				return TryGetOpencvConversionCodeFromUYVY(outEncoding);
				break;
			case ImageEncoding::YUYV:
				return TryGetOpencvConversionCodeFromYUYV(outEncoding);
				break;
			case ImageEncoding::Jpeg:
			case ImageEncoding::Mjpeg:
				// OpenCV does not seem to have conversion codes for converting to Jpeg or Mjpeg.
				return std::nullopt;
				break;
		}

		return std::nullopt;
	}
}

#endif
