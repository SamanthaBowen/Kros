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

#ifndef Kros_Aux_X11_KeyCode_hpp
#define Kros_Aux_X11_KeyCode_hpp

namespace Kros::Aux::X11
{
	/*!
		\brief Represents an X11 ID of a physical keyboard key.
	*/
	class KeyCode
	{
		public:
			KeyCode();
			constexpr explicit KeyCode(uint8_t value);

			constexpr explicit operator uint8_t() const;
			constexpr explicit operator uint8_t &();
		private:
			uint8_t mValue;
	};

	inline KeyCode::KeyCode() :
		mValue()
	{
	}

	inline constexpr KeyCode::KeyCode(uint8_t value) :
		mValue(value)
	{
	}

	inline constexpr KeyCode::operator uint8_t() const
	{
		return mValue;
	}

	inline constexpr KeyCode::operator uint8_t &()
	{
		return mValue;
	}
}

#endif
