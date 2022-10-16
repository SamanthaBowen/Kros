#ifndef Kros_Aux_Media_Video_Subimage_hpp
#define Kros_Aux_Media_Video_Subimage_hpp

#include <Kros/Utils/Slicing/slice.hpp>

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
			constexpr Subimage(Image &wholeImage, const Utils::slice &pixelsSlice);
			
			constexpr Image &GetWholeImage() const;
			constexpr const Utils::slice &GetPixelsSlice() const;
			Utils::slice GetPlaneDataSlice(size_t planeIndex) const;

			constexpr bool GetIsWholeImage() const;
		private:
			Image *mImageWhole;
			Utils::slice mSlice;
	};

	//! \brief A sliced readonly view of an Image.
	class ConstSubimage
	{
		public:
			constexpr ConstSubimage(const Subimage &other);
			ConstSubimage(const Image &wholeImage);
			constexpr ConstSubimage(const Image &wholeImage, const Utils::slice &pixelsSlice);

			constexpr const Image &GetWholeImage() const;
			constexpr const Utils::slice &GetPixelsSlice() const;
			Utils::slice GetPlaneDataSlice(size_t planeIndex) const;

			constexpr bool GetIsWholeImage() const;
		private:
			const Image *mImageWhole;
			Utils::slice mSlice;
	};
	
	inline constexpr Subimage MakeSubimage(Image &wholeImage, const Utils::slice &pixelsSlice)
	{
		return Subimage(wholeImage, pixelsSlice);
	}

	inline constexpr ConstSubimage MakeSubimage(const Image &wholeImage, const Utils::slice &pixelsSlice)
	{
		return ConstSubimage(wholeImage, pixelsSlice);
	}

	inline Subimage::Subimage(Image& wholeImage) :
		Subimage
		(
			wholeImage,
			Utils::slice(0, wholeImage.GetFormat().get().GetPixelCount())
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
			Utils::slice(0, wholeImage.GetFormat().get().GetPixelCount())
		)
	{
	}

	inline constexpr Subimage::Subimage(Image &wholeImage, const Utils::slice &pixelsSlice) :
		mImageWhole(&wholeImage),
		mSlice(pixelsSlice)
	{
	}

	inline constexpr ConstSubimage::ConstSubimage(const Image &wholeImage, const Utils::slice &pixelsSlice) :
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

	inline constexpr const Utils::slice &Subimage::GetPixelsSlice() const
	{
		return mSlice;
	}

	inline constexpr const Utils::slice &ConstSubimage::GetPixelsSlice() const
	{
		return mSlice;
	}

	inline Utils::slice Subimage::GetPlaneDataSlice(size_t planeIndex) const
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

	inline Utils::slice ConstSubimage::GetPlaneDataSlice(size_t planeIndex) const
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
		return mSlice == Utils::slice(0, X(wholeImageResolution)*Y(wholeImageResolution));
	}

	inline constexpr bool ConstSubimage::GetIsWholeImage() const
	{
		const auto wholeImageResolution = mImageWhole->GetFormat().get().GetResolution();
		return mSlice == Utils::slice(0, X(wholeImageResolution)*Y(wholeImageResolution));
	}
}

#endif
