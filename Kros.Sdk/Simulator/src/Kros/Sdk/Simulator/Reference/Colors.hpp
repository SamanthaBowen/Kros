#ifndef Kros_Sdk_Simulator_Reference_Colors_hpp
#define Kros_Sdk_Simulator_Reference_Colors_hpp

#include <Kros/Aux/Graphics/Colors/Color.hpp>
#include <Kros/Aux/Graphics/Colors/Rgb.hpp>

namespace Kros::Sdk::Simulator::Reference
{
	namespace detail
	{
		constexpr Kros::Aux::Graphics::Colors::Color FromRgb(Kros::Aux::Graphics::Colors::Rgb<float> relative)
		{
			return
				{
					relative.R,
					relative.G,
					relative.B
				};
		}

		constexpr Kros::Aux::Graphics::Colors::Color FromR8G8B8(uint8_t red, uint8_t green, uint8_t blue)
		{
			return FromRgb(Kros::Aux::Graphics::Colors::Rgb<uint8_t>(red, green, blue));
		}
	}

	constexpr auto Black			= detail::FromR8G8B8(0x00, 0x00, 0x00);	//!< \brief Same as standard HTML color Black.
	constexpr auto DarkCyan			= detail::FromR8G8B8(0x00, 0x8B, 0x8B);	//!< \brief Same as standard HTML color Dark Cyan.
	constexpr auto DodgerBlue		= detail::FromR8G8B8(0x1E, 0x90, 0xFF);	//!< \brief Same as standard HTML color Dodger Blue.
	constexpr auto MediumSeaGreen	= detail::FromR8G8B8(0x3C, 0xB3, 0x71);	//!< \brief Same as standard HTML color Medium Sea Green.
	constexpr auto LimeGreen		= detail::FromR8G8B8(0x32, 0xCD, 0x32);	//!< \brief Same as standard HTML color Lime Green.
	constexpr auto Tomato			= detail::FromR8G8B8(0xFF, 0x63, 0x47);	//!< \brief Same as standard HTML color Tomato.
	constexpr auto WebOrange		= detail::FromR8G8B8(0xFF, 0xA5, 0x00);	//!< \brief Same as standard HTML color Orange.
	constexpr auto WebViolet		= detail::FromR8G8B8(0xEE, 0x82, 0xEE);	//!< \brief Same as standard HTML color Violet.
	constexpr auto Grey				= detail::FromR8G8B8(0x80, 0x80, 0x80);	//!< \brief Same as standard HTML color Grey.
}

#endif
