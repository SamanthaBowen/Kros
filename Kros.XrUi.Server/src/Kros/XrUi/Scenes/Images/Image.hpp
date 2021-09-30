#ifndef Kros_XrUi_Scenes_Image_hpp
#define Kros_XrUi_Scenes_Image_hpp

#include <boost/qvm/vec.hpp>
#include <boost/qvm/vec_access.hpp>
#include "ImageFormat.hpp"
#include "../Elements/ElementBuffer.hpp"

#include "Image2d.hpp"

namespace Kros::XrUi::Scenes
{
	class Image
	{
		public:
			Image(ImageFormat format);
			Image(ElementFormat pixelFormat, ImageShape shape);

			Image(Image2d&& other);

			ImageFormat GetFormat() const;
			ElementFormat GetPixelFormat() const;
			const ImageShape& GetShape() const;
			size_t GetMipmapCount() const;

			ElementBuffer &GetPixelBuffer();
			const ElementBuffer &GetPixelBuffer() const;
		private:
			ElementBuffer mPixelBuffer;
			ImageShape mShape;
			size_t mMipmapCount;
	};

	inline Image::Image(ImageFormat format) :
		mPixelBuffer(format.PixelFormat, format.Shape.GetPixelCount()),
		mShape(format.Shape),
		mMipmapCount(format.MipmapCount)
	{
		if (mMipmapCount > 1)
			throw std::logic_error("Internal Kros Error: Mipmaps not yet supported for CPU-side images.");
	}

	inline Image::Image(ElementFormat pixelFormat, ImageShape shape) :
		Image(ImageFormat { pixelFormat, shape, 1 })
	{
	}

	inline Image::Image(Image2d&& other) :
		mPixelBuffer(std::move(other.GetPixelBuffer())),
		mShape(other.GetShape()),
		mMipmapCount(other.GetMipmapCount())
	{
	}

	inline ImageFormat Image::GetFormat() const
	{
		return { GetPixelFormat(), GetShape(), GetMipmapCount() };
	}

	inline ElementFormat Image::GetPixelFormat() const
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

	inline ElementBuffer &Image::GetPixelBuffer()
	{
		return mPixelBuffer;
	}

	inline const ElementBuffer &Image::GetPixelBuffer() const
	{
		return mPixelBuffer;
	}
}

#endif
