#ifndef Unicorn_Aux_X11_detail_Pixel
#define Unicorn_Aux_X11_detail_Pixel

#include "PixelMask.hpp"

namespace Unicorn::Aux::X11::detail
{
	class Pixel
	{
		public:
			Pixel();
			constexpr explicit Pixel(uint32_t value);

			constexpr explicit operator uint32_t() const;
			constexpr explicit operator uint32_t &();

			constexpr bool operator ==(const Pixel &rhs) const;
			constexpr Pixel operator |(PixelMask rhs) const;
			constexpr Pixel operator &(PixelMask rhs) const;
		private:
			uint32_t mValue;
	};

	inline Pixel::Pixel() :
		mValue()
	{
	}

	inline constexpr Pixel::Pixel(uint32_t value) :
		mValue(value)
	{
	}

	inline constexpr Pixel::operator uint32_t() const
	{
		return mValue;
	}

	inline constexpr Pixel::operator uint32_t &()
	{
		return mValue;
	}

	inline constexpr bool Pixel::operator ==(const Pixel &rhs) const
	{
		return mValue == rhs.mValue;
	}

	inline constexpr Pixel Pixel::operator |(PixelMask rhs) const
	{
		return Pixel(mValue | uint32_t(rhs));
	}

	inline constexpr Pixel Pixel::operator &(PixelMask rhs) const
	{
		return Pixel(mValue & uint32_t(rhs));
	}
}

#endif
