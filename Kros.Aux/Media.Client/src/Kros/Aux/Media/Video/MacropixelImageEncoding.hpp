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

#ifndef Kros_Aux_Media_Video_MacropixelImageEncoding_hpp
#define Kros_Aux_Media_Video_MacropixelImageEncoding_hpp

#include <boost/qvm/vec.hpp>
#include <boost/qvm/vec_access.hpp>

#include "ImageEncoding.hpp"

namespace Kros::Aux::Media::Video
{
	//! \brief An encoding scheme for Images where pixels or contigious groups of pixels (called macropixels) are encoded independently.
	enum class MacropixelImageEncoding
	{
		B8G8R8		= std::underlying_type_t<ImageEncoding>(ImageEncoding::B8G8R8),
		R8G8B8		= std::underlying_type_t<ImageEncoding>(ImageEncoding::R8G8B8),
		B8G8R8A8	= std::underlying_type_t<ImageEncoding>(ImageEncoding::B8G8R8A8),
		R8G8B8A8	= std::underlying_type_t<ImageEncoding>(ImageEncoding::R8G8B8A8),
		A8R8G8B8	= std::underlying_type_t<ImageEncoding>(ImageEncoding::A8R8G8B8),
		UYVY		= std::underlying_type_t<ImageEncoding>(ImageEncoding::UYVY),
		YUYV		= std::underlying_type_t<ImageEncoding>(ImageEncoding::YUYV)
	};

	class MacropixelImageEncodingInfo
	{
		public:
			static std::optional<MacropixelImageEncodingInfo> TryGet(ImageEncoding encoding);

			MacropixelImageEncodingInfo(MacropixelImageEncoding encoding);

			constexpr operator MacropixelImageEncoding() const;
			constexpr operator ImageEncoding() const;

			int GetOpencvMatType() const;

			constexpr size_t GetMacropixelDataSize() const;
			boost::qvm::vec<size_t, 2> GetMacropixelResolution() const;
			size_t GetMacropixelPixelCount() const;

			//! \brief Get whether the resolution of the macropixel is exactly 1 pixel.
			bool GetIsMacropixelPixel() const;

			bool GetHasAlphaChannel() const;
		private:
			MacropixelImageEncoding mEncoding;
			size_t mMacropixelSize;
			boost::qvm::vec<size_t, 2> mMacropixelResolution;
			bool mHasAlphaChannel;
	};

	inline std::optional<MacropixelImageEncodingInfo> MacropixelImageEncodingInfo::TryGet(ImageEncoding encoding)
	{
		switch (encoding)
		{
			case ImageEncoding::B8G8R8:
			case ImageEncoding::R8G8B8:
			case ImageEncoding::B8G8R8A8:
			case ImageEncoding::R8G8B8A8:
			case ImageEncoding::A8R8G8B8:
			case ImageEncoding::UYVY:
			case ImageEncoding::YUYV:
				return MacropixelImageEncodingInfo(MacropixelImageEncoding(encoding));
				break;
			case ImageEncoding::Jpeg:
			case ImageEncoding::Mjpeg:
				return std::nullopt;
				break;
		}
	}

	inline MacropixelImageEncodingInfo::MacropixelImageEncodingInfo(MacropixelImageEncoding encoding) :
		mEncoding(encoding)
	{
		switch (mEncoding)
		{
			// Pixel Image Encodings
			case MacropixelImageEncoding::B8G8R8:
			case MacropixelImageEncoding::R8G8B8:
				mMacropixelSize = 3;
				mMacropixelResolution = { 1, 1 };
				mHasAlphaChannel = false;
				break;
			case MacropixelImageEncoding::B8G8R8A8:
			case MacropixelImageEncoding::R8G8B8A8:
			case MacropixelImageEncoding::A8R8G8B8:
				mMacropixelSize = 4,
				mMacropixelResolution = { 1, 1 };
				mHasAlphaChannel = true;
				break;

			// 2x1 Macropixel Image Encodings
			case MacropixelImageEncoding::UYVY:
			case MacropixelImageEncoding::YUYV:
				mMacropixelSize = 4;
				mMacropixelResolution = { 2, 1 };
				mHasAlphaChannel = false;
				break;
		}
	}

	inline constexpr MacropixelImageEncodingInfo::operator MacropixelImageEncoding() const
	{
		return mEncoding;
	}

	inline constexpr MacropixelImageEncodingInfo::operator ImageEncoding() const
	{
		return ImageEncoding(mEncoding);
	}

	inline constexpr size_t MacropixelImageEncodingInfo::GetMacropixelDataSize() const
	{
		return mMacropixelSize;
	}

	inline boost::qvm::vec<size_t, 2> MacropixelImageEncodingInfo::GetMacropixelResolution() const
	{
		return mMacropixelResolution;
	}
	
	inline size_t MacropixelImageEncodingInfo::GetMacropixelPixelCount() const
	{
		return X(mMacropixelResolution) * Y(mMacropixelResolution);
	}

	inline bool MacropixelImageEncodingInfo::GetIsMacropixelPixel() const
	{
		return GetMacropixelPixelCount() == 1;
	}

	inline bool MacropixelImageEncodingInfo::GetHasAlphaChannel() const
	{
		return mHasAlphaChannel;
	}
}

#endif
