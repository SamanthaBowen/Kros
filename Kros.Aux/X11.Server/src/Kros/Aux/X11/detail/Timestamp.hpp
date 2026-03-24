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

#ifndef Kros_Aux_X11_detail_Timestamp
#define Kros_Aux_X11_detail_Timestamp

namespace Kros::Aux::X11::detail
{
	class Timestamp
	{
		public:
			static const Timestamp CurrentTimeOption;

			Timestamp();
			constexpr explicit Timestamp(uint32_t value);

			constexpr explicit operator uint32_t() const;
			constexpr explicit operator uint32_t &();

			constexpr bool operator ==(const Timestamp &rhs) const;
		private:
			uint32_t mValue;
	};

	inline Timestamp::Timestamp() :
		mValue()
	{
	}

	inline constexpr Timestamp::Timestamp(uint32_t value) :
		mValue(value)
	{
	}

	constexpr Timestamp Timestamp::CurrentTimeOption = Timestamp(0);

	inline constexpr Timestamp::operator uint32_t() const
	{
		return mValue;
	}

	inline constexpr Timestamp::operator uint32_t &()
	{
		return mValue;
	}

	inline constexpr bool Timestamp::operator ==(const Timestamp &rhs) const
	{
		return mValue == rhs.mValue;
	}
}

#endif
