#ifndef Unicorn_Aux_Media_Video_Subimage_hpp
#define Unicorn_Aux_Media_Video_Subimage_hpp

#include <Unicorn/Utils/Slicing/slice.hpp>

#include "Image.hpp"

namespace Unicorn::Aux::Media::Video
{
	class ConstSubimage;

	class Subimage
	{
		public:
			constexpr Subimage(Image &wholeImage, const Utils::slice &pixelsSlice);
			
			constexpr Image &GetWholeImage() const;
			constexpr const Utils::slice &GetPixelsSlice() const;
		private:
			Image *mImageWhole;
			Utils::slice mSlice;
	};

	class ConstSubimage
	{
		public:
			constexpr ConstSubimage(const Subimage &other);
			constexpr ConstSubimage(const Image &wholeImage, const Utils::slice &pixelsSlice);

			constexpr const Image &GetWholeImage() const;
			constexpr const Utils::slice &GetPixelsSlice() const;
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

	inline constexpr Subimage::Subimage(Image &wholeImage, const Utils::slice &pixelsSlice) :
		mImageWhole(&wholeImage),
		mSlice(pixelsSlice)
	{
	}

	inline constexpr Image &Subimage::GetWholeImage() const
	{
		return *mImageWhole;
	}

	inline constexpr const Utils::slice &Subimage::GetPixelsSlice() const
	{
		return mSlice;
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

	inline constexpr const Image &ConstSubimage::GetWholeImage() const
	{
		return *mImageWhole;
	}

	inline constexpr const Utils::slice &ConstSubimage::GetPixelsSlice() const
	{
		return mSlice;
	}
}

#endif
