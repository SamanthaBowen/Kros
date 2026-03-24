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

#ifndef Kros_Aux_X11_detail_Pixel
#define Kros_Aux_X11_detail_Pixel

#include "PixelMask.hpp"

namespace Kros::Aux::X11::detail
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
