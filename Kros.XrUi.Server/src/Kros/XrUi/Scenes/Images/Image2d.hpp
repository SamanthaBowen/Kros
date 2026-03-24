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

#ifndef Kros_XrUi_Scenes_Image2d_hpp
#define Kros_XrUi_Scenes_Image2d_hpp

#include <boost/qvm/swizzle.hpp>
#include <boost/qvm/vec.hpp>
#include <boost/qvm/vec_access.hpp>

#include <Kros/Utils/Geometry/BoxEdges2d.hpp>

#include "Image2dFormat.hpp"
#include "../Elements/StructBuffer.hpp"

namespace Kros::XrUi::Scenes
{
	class Image2d
	{
		public:
			Image2d(Image2dFormat format);
			Image2d(StructFormat pixelFormat, boost::qvm::vec<size_t, 2> resolution);
			Image2d(StructFormat pixelFormat, size_t width, size_t height);
			Image2d(StructBuffer pixelBuffer, boost::qvm::vec<size_t, 2> resolution);

			ConstElementReference at(size_t x, size_t y) const;
			ElementReference at(size_t x, size_t y);

			Image2dFormat GetFormat() const;
			StructFormat GetPixelFormat() const;
			ImageShape GetShape() const;
			boost::qvm::vec<size_t, 2> GetResolution() const;
			size_t GetWidth() const;
			size_t GetHeight() const;
			size_t GetMipmapCount() const;

			StructBuffer &GetPixelBuffer();
			const StructBuffer &GetPixelBuffer() const;

			void Blit
			(
				const Image2d& subimage,
				Utils::BoxEdges2d<size_t> subimageSlice,
				boost::qvm::vec<size_t, 2> startCorner
			);
		private:
			boost::qvm::vec<size_t, 2> mResolution;
			StructBuffer mPixelBuffer;
			size_t mMipmapCount;
	};

	inline Image2d::Image2d(Image2dFormat format) :
		mResolution(format.Resolution),
		mPixelBuffer(format.PixelFormat, X(mResolution) * Y(mResolution)),
		mMipmapCount(format.MipmapCount)
	{
		if (mMipmapCount > 1)
			throw std::logic_error("Internal Kros Error: Mipmaps not yet supported for CPU-side images.");
	}

	inline Image2d::Image2d(StructBuffer pixelBuffer, boost::qvm::vec<size_t, 2> resolution) :
		mResolution(resolution),
		mPixelBuffer(std::move(pixelBuffer)),
		mMipmapCount(1)
	{
		if (mPixelBuffer.GetElementCount() != X(mResolution) * Y(mResolution))
			throw std::logic_error("Pixel buffer and image shape have different pixel counts.");
	}

	inline Image2d::Image2d(StructFormat pixelFormat, boost::qvm::vec<size_t, 2> resolution) :
		Image2d(Image2dFormat { pixelFormat, resolution, 1 })
	{
	}

	inline Image2d::Image2d(StructFormat pixelFormat, size_t width, size_t height) :
		Image2d(pixelFormat, { width, height })
	{
	}

	inline ConstElementReference Image2d::at(size_t x, size_t y) const
	{
		return GetPixelBuffer().at(x + y * GetWidth());
	}

	inline ElementReference Image2d::at(size_t x, size_t y)
	{
		return GetPixelBuffer().at(x + y * GetWidth());
	}

	inline Image2dFormat Image2d::GetFormat() const
	{
		return { GetPixelFormat(), GetResolution(), GetMipmapCount() };
	}

	inline StructFormat Image2d::GetPixelFormat() const
	{
		return GetPixelBuffer().GetElementFormat();
	}

	inline ImageShape Image2d::GetShape() const
	{
		return ImageShape(ImageType::_2d, XY1(GetResolution()), 1);
	}

	inline boost::qvm::vec<size_t, 2> Image2d::GetResolution() const
	{
		return mResolution;
	}

	inline size_t Image2d::GetWidth() const
	{
		return X(mResolution);
	}

	inline size_t Image2d::GetHeight() const
	{
		return Y(mResolution);
	}

	inline size_t Image2d::GetMipmapCount() const
	{
		return mMipmapCount;
	}

	inline StructBuffer &Image2d::GetPixelBuffer()
	{
		return mPixelBuffer;
	}

	inline const StructBuffer &Image2d::GetPixelBuffer() const
	{
		return mPixelBuffer;
	}
}

#endif
