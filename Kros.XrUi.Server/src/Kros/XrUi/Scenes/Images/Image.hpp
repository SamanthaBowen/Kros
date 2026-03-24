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

#ifndef Kros_XrUi_Scenes_Image_hpp
#define Kros_XrUi_Scenes_Image_hpp

#include <boost/qvm/vec.hpp>
#include <boost/qvm/vec_access.hpp>
#include "ImageFormat.hpp"
#include "../Elements/StructBuffer.hpp"

#include "Image2d.hpp"

namespace Kros::XrUi::Scenes
{
	class Image
	{
		public:
			Image(Image2d&& other);

			Image(ImageFormat format);
			Image(Image2dFormat format);
			Image(StructFormat pixelFormat, ImageShape shape);
			Image(StructBuffer pixelBuffer, ImageShape shape);

			ImageFormat GetFormat() const;
			StructFormat GetPixelFormat() const;
			const ImageShape& GetShape() const;
			size_t GetMipmapCount() const;

			StructBuffer &GetPixelBuffer();
			const StructBuffer &GetPixelBuffer() const;
		private:
			StructBuffer mPixelBuffer;
			ImageShape mShape;
			size_t mMipmapCount;
	};

	inline Image::Image(Image2d&& other) :
		mPixelBuffer(std::move(other.GetPixelBuffer())),
		mShape(other.GetShape()),
		mMipmapCount(other.GetMipmapCount())
	{
	}

	inline Image::Image(ImageFormat format) :
		mPixelBuffer(format.PixelFormat, format.Shape.GetPixelCount()),
		mShape(format.Shape),
		mMipmapCount(format.MipmapCount)
	{
		if (mMipmapCount > 1)
			throw std::logic_error("Internal Kros Error: Mipmaps not yet supported for CPU-side images.");
	}

	inline Image::Image(Image2dFormat format) :
		Image(ImageFormat(format))
	{
	}

	inline Image::Image(StructBuffer pixelBuffer, ImageShape shape) :
		mPixelBuffer(std::move(pixelBuffer)),
		mShape(shape),
		mMipmapCount(1)
	{
		if (mPixelBuffer.GetElementCount() != shape.GetPixelCount())
			throw std::logic_error("Pixel buffer and image shape have different pixel counts.");
	}

	inline Image::Image(StructFormat pixelFormat, ImageShape shape) :
		Image(ImageFormat { pixelFormat, shape })
	{
	}

	inline ImageFormat Image::GetFormat() const
	{
		return { GetPixelFormat(), GetShape(), GetMipmapCount() };
	}

	inline StructFormat Image::GetPixelFormat() const
	{
		return GetPixelBuffer().GetElementFormat();
	}

	inline const ImageShape& Image::GetShape() const
	{
		return mShape;
	}

	inline size_t Image::GetMipmapCount() const
	{
		return mMipmapCount;
	}

	inline StructBuffer &Image::GetPixelBuffer()
	{
		return mPixelBuffer;
	}

	inline const StructBuffer &Image::GetPixelBuffer() const
	{
		return mPixelBuffer;
	}
}

#endif
