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

#ifndef Kros_Aux_X11_detail_PixelMask
#define Kros_Aux_X11_detail_PixelMask

#include <limits>

namespace Kros::Aux::X11::detail
{
	class PixelMask
	{
		public:
			static const PixelMask All;
			static const PixelMask None;

			PixelMask();
			constexpr explicit PixelMask(uint32_t value);

			constexpr explicit operator uint32_t() const;
			constexpr explicit operator uint32_t &();

			constexpr bool operator ==(const PixelMask &rhs) const;
			constexpr PixelMask operator |(PixelMask rhs) const;
			constexpr PixelMask operator &(PixelMask rhs) const;
		private:
			uint32_t mValue;
	};

	inline PixelMask::PixelMask() :
		mValue()
	{
	}

	inline constexpr PixelMask::PixelMask(uint32_t value) :
		mValue(value)
	{
	}

	constexpr PixelMask PixelMask::All { std::numeric_limits<uint32_t>::max() };
	constexpr PixelMask PixelMask::None { 0 };

	inline constexpr PixelMask::operator uint32_t() const
	{
		return mValue;
	}

	inline constexpr PixelMask::operator uint32_t &()
	{
		return mValue;
	}

	inline constexpr bool PixelMask::operator ==(const PixelMask &rhs) const
	{
		return mValue == rhs.mValue;
	}

	inline constexpr PixelMask PixelMask::operator |(PixelMask rhs) const
	{
		return PixelMask(mValue | rhs.mValue);
	}

	inline constexpr PixelMask PixelMask::operator &(PixelMask rhs) const
	{
		return PixelMask(mValue & rhs.mValue);
	}
}

#endif
