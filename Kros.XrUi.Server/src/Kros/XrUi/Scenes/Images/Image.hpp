#ifndef Kros_XrUi_Scenes_Image_hpp
#define Kros_XrUi_Scenes_Image_hpp

#include <boost/qvm/vec.hpp>
#include <boost/qvm/vec_access.hpp>
#include "ImageFormat.hpp"
#include "../Elements/ElementBuffer.hpp"

namespace Kros::XrUi::Scenes
{
	class Image
	{
		public:
			Image(ImageFormat format);
			Image(ElementFormat pixelFormat, boost::qvm::vec<size_t, 2> resolution);

			ImageFormat GetFormat() const;
			boost::qvm::vec<size_t, 2> GetResolution() const;
			size_t GetWidth() const;
			size_t GetHeight() const;
			ElementFormat GetPixelFormat() const;

			ElementBuffer &GetPixelBuffer();
			const ElementBuffer &GetPixelBuffer() const;
		private:
			size_t mWidth;
			ElementBuffer mPixelBuffer;
	};

	inline Image::Image(ImageFormat format) :
		mWidth(X(format.Resolution)),
		mPixelBuffer(format.PixelFormat, X(format.Resolution) * Y(format.Resolution))
	{
	}

	inline Image::Image(ElementFormat pixelFormat, boost::qvm::vec<size_t, 2> resolution) :
		Image(ImageFormat { resolution, pixelFormat })
	{
	}

	inline ImageFormat Image::GetFormat() const
	{
		return { GetResolution(), GetPixelFormat() };
	}

	inline boost::qvm::vec<size_t, 2> Image::GetResolution() const
	{
		return { mWidth, GetHeight() };
	}

	inline size_t Image::GetWidth() const
	{
		return mWidth;
	}

	inline size_t Image::GetHeight() const
	{
		return GetPixelBuffer().GetElementCount()/mWidth;
	}

	inline ElementFormat Image::GetPixelFormat() const
	{
		return GetPixelBuffer().GetElementFormat();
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
