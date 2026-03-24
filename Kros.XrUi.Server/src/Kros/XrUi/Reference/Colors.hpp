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

#ifndef Kros_XrUi_Reference_Colors_hpp
#define Kros_XrUi_Reference_Colors_hpp

#include <Kros/Aux/Graphics/Colors/Color.hpp>
#include <Kros/Aux/Graphics/Colors/Rgb.hpp>
#include <Kros/Aux/Graphics/Colors/IccProfile.hpp>

namespace Kros::XrUi::Reference
{
	namespace detail
	{
		inline Aux::Graphics::Colors::Color FromR8G8B8(uint8_t red, uint8_t green, uint8_t blue)
		{
			return
				Aux::Graphics::Colors::IccProfile::GetSrgbProfile()->GetConverterToColor<Aux::Graphics::Colors::Rgb<uint8_t>>()
				(
					Aux::Graphics::Colors::Rgb<uint8_t>(red, green, blue)
				);
		}
	}

	inline auto Black			= detail::FromR8G8B8(0x00, 0x00, 0x00);	//!< \brief Same as standard HTML color Black.
	inline auto DarkCyan		= detail::FromR8G8B8(0x00, 0x8B, 0x8B);	//!< \brief Same as standard HTML color Dark Cyan.
	inline auto DodgerBlue		= detail::FromR8G8B8(0x1E, 0x90, 0xFF);	//!< \brief Same as standard HTML color Dodger Blue.
	inline auto MediumSeaGreen	= detail::FromR8G8B8(0x3C, 0xB3, 0x71);	//!< \brief Same as standard HTML color Medium Sea Green.
	inline auto LightGrey		= detail::FromR8G8B8(0xD3, 0xD3, 0xD3); //!< \brief Same as standard HTML color Light Grey.
	inline auto LimeGreen		= detail::FromR8G8B8(0x32, 0xCD, 0x32);	//!< \brief Same as standard HTML color Lime Green.
	inline auto Tomato			= detail::FromR8G8B8(0xFF, 0x63, 0x47);	//!< \brief Same as standard HTML color Tomato.
	inline auto WebOrange		= detail::FromR8G8B8(0xFF, 0xA5, 0x00);	//!< \brief Same as standard HTML color Orange.
	inline auto WebViolet		= detail::FromR8G8B8(0xEE, 0x82, 0xEE);	//!< \brief Same as standard HTML color Violet.
	inline auto White			= detail::FromR8G8B8(0xFF, 0xFF, 0xFF); //!< \brief Same as standard HTML color White.
	inline auto WhiteSmoke		= detail::FromR8G8B8(0xF5, 0xF5, 0xF5); //!< \brief Same as standard HTML color White Smoke.
	inline auto Grey			= detail::FromR8G8B8(0x80, 0x80, 0x80);	//!< \brief Same as standard HTML color Grey.
	inline auto Grey20			= detail::FromR8G8B8(0x33, 0x33, 0x33);	//!< \brief 20% Grey.
}

#endif
