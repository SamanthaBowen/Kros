#ifndef Unicorn_Aux_Media_Video_Subimage_hpp
#define Unicorn_Aux_Media_Video_Subimage_hpp

#include "Image.hpp"
#include "ImageSlice.hpp"

namespace Unicorn::Aux::Media::Video
{
	class ConstSubimage;

	class Subimage
	{
		public:
			constexpr Subimage(Image &wholeImage, const ImageSlice &slice);
			
			constexpr Image &GetWholeImage() const;
			constexpr const ImageSlice &GetSlice() const;
		private:
			Image *mImageWhole;
			ImageSlice mSlice;
	};

	class ConstSubimage
	{
		public:
			constexpr ConstSubimage(const Subimage &other);
			constexpr ConstSubimage(const Image &wholeImage, const ImageSlice &slice);

			constexpr const Image &GetWholeImage() const;
			constexpr const ImageSlice &GetSlice() const;
		private:
			const Image *mImageWhole;
			ImageSlice mSlice;
	};
	
	inline constexpr Subimage MakeSubimage(Image &wholeImage, const ImageSlice &slice)
	{
		return Subimage(wholeImage, slice);
	}

	inline constexpr ConstSubimage MakeSubimage(const Image &wholeImage, const ImageSlice &slice)
	{
		return ConstSubimage(wholeImage, slice);
	}

	inline constexpr Subimage::Subimage(Image &wholeImage, const ImageSlice &slice) :
		mImageWhole(&wholeImage),
		mSlice(slice)
	{
	}

	inline constexpr Image &Subimage::GetWholeImage() const
	{
		return *mImageWhole;
	}

	inline constexpr const ImageSlice &Subimage::GetSlice() const
	{
		return mSlice;
	}

	inline constexpr ConstSubimage::ConstSubimage(const Image &wholeImage, const ImageSlice &slice) :
		mImageWhole(&wholeImage),
		mSlice(slice)
	{
	}

	inline constexpr ConstSubimage::ConstSubimage(const Subimage &other) :
		ConstSubimage(other.GetWholeImage(), other.GetSlice())
	{
	}

	inline constexpr const Image &ConstSubimage::GetWholeImage() const
	{
		return *mImageWhole;
	}

	inline constexpr const ImageSlice &ConstSubimage::GetSlice() const
	{
		return mSlice;
	}
}

#endif
