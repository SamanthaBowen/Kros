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

#ifndef Kros_Aux_Media_Video_Subimage_hpp
#define Kros_Aux_Media_Video_Subimage_hpp

#include <cupl/slicing/slice.hpp>

#include "Image.hpp"

namespace Kros::Aux::Media::Video
{
	class ConstSubimage;

	//! \brief A sliced proxy of an Image.
	class Subimage
	{
		public:
			Subimage(Image &wholeImage);
			Subimage(Image &&wholeImage);
			constexpr Subimage(Image &wholeImage, const cupl::slice &pixelsSlice);
			
			constexpr Image &GetWholeImage() const;
			constexpr const cupl::slice &GetPixelsSlice() const;
			cupl::slice GetPlaneDataSlice(size_t planeIndex) const;

			constexpr bool GetIsWholeImage() const;
		private:
			Image *mImageWhole;
			cupl::slice mSlice;
	};

	//! \brief A sliced readonly view of an Image.
	class ConstSubimage
	{
		public:
			constexpr ConstSubimage(const Subimage &other);
			ConstSubimage(const Image &wholeImage);
			constexpr ConstSubimage(const Image &wholeImage, const cupl::slice &pixelsSlice);

			constexpr const Image &GetWholeImage() const;
			constexpr const cupl::slice &GetPixelsSlice() const;
			cupl::slice GetPlaneDataSlice(size_t planeIndex) const;

			constexpr bool GetIsWholeImage() const;
		private:
			const Image *mImageWhole;
			cupl::slice mSlice;
	};
	
	inline constexpr Subimage MakeSubimage(Image &wholeImage, const cupl::slice &pixelsSlice)
	{
		return Subimage(wholeImage, pixelsSlice);
	}

	inline constexpr ConstSubimage MakeSubimage(const Image &wholeImage, const cupl::slice &pixelsSlice)
	{
		return ConstSubimage(wholeImage, pixelsSlice);
	}

	inline Subimage::Subimage(Image& wholeImage) :
		Subimage
		(
			wholeImage,
			cupl::slice(0, wholeImage.GetFormat().get().GetPixelCount())
		)
	{
	}

	inline Subimage::Subimage(Image&& wholeImage) :
		Subimage(wholeImage)
	{
	}

	inline ConstSubimage::ConstSubimage(const Image& wholeImage) :
		ConstSubimage
		(
			wholeImage,
			cupl::slice(0, wholeImage.GetFormat().get().GetPixelCount())
		)
	{
	}

	inline constexpr Subimage::Subimage(Image &wholeImage, const cupl::slice &pixelsSlice) :
		mImageWhole(&wholeImage),
		mSlice(pixelsSlice)
	{
	}

	inline constexpr ConstSubimage::ConstSubimage(const Image &wholeImage, const cupl::slice &pixelsSlice) :
		mImageWhole(&wholeImage),
		mSlice(pixelsSlice)
	{
	}

	inline constexpr ConstSubimage::ConstSubimage(const Subimage &other) :
		ConstSubimage(other.GetWholeImage(), other.GetPixelsSlice())
	{
	}

	inline constexpr Image &Subimage::GetWholeImage() const
	{
		return *mImageWhole;
	}

	inline constexpr const Image &ConstSubimage::GetWholeImage() const
	{
		return *mImageWhole;
	}

	inline constexpr const cupl::slice &Subimage::GetPixelsSlice() const
	{
		return mSlice;
	}

	inline constexpr const cupl::slice &ConstSubimage::GetPixelsSlice() const
	{
		return mSlice;
	}

	inline cupl::slice Subimage::GetPlaneDataSlice(size_t planeIndex) const
	{
		const auto& planeFormat = mImageWhole->GetFormat().get().GetPlane(planeIndex);
		const auto macropixelResolution = planeFormat.MacropixelResolution.value();

		// TODO: Support macropixels more than 1-pixel tall.
		if (Y(macropixelResolution) != 1)
			throw std::logic_error("Internal Kros Error: Macropixels with height > 1 pixel not yet supported.");
		
		if (mSlice.is_divisible_by(X(macropixelResolution)))
		{
			const auto macropixelDataSize = planeFormat.MacropixelDataSize.value();
			return mSlice * macropixelDataSize / X(macropixelResolution);
		}
		else
			throw std::logic_error("Slice can not include partial macropixels.");
	}

	inline cupl::slice ConstSubimage::GetPlaneDataSlice(size_t planeIndex) const
	{
		const auto& planeFormat = mImageWhole->GetFormat().get().GetPlane(planeIndex);
		const auto macropixelResolution = planeFormat.MacropixelResolution.value();

		// TODO: Support macropixels more than 1-pixel tall.
		if (Y(macropixelResolution) != 1)
			throw std::logic_error("Internal Kros Error: Macropixels with height > 1 pixel not yet supported.");
		
		if (mSlice.is_divisible_by(X(macropixelResolution)))
		{
			const auto macropixelDataSize = planeFormat.MacropixelDataSize.value();
			return mSlice * macropixelDataSize / X(macropixelResolution);
		}
		else
			throw std::logic_error("Slice can not include partial macropixels.");
	}

	inline constexpr bool Subimage::GetIsWholeImage() const
	{
		const auto wholeImageResolution = mImageWhole->GetFormat().get().GetResolution();
		return mSlice == cupl::slice(0, X(wholeImageResolution)*Y(wholeImageResolution));
	}

	inline constexpr bool ConstSubimage::GetIsWholeImage() const
	{
		const auto wholeImageResolution = mImageWhole->GetFormat().get().GetResolution();
		return mSlice == cupl::slice(0, X(wholeImageResolution)*Y(wholeImageResolution));
	}
}

#endif
