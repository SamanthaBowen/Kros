#ifndef Unicorn_Sdk_Simulator_Reference_Colors_hpp
#define Unicorn_Sdk_Simulator_Reference_Colors_hpp

#include <Unicorn/Aux/Graphics/Colors/Color.hpp>
#include <Unicorn/Aux/Graphics/Colors/Rgb.hpp>

namespace Unicorn::Sdk::Simulator::Reference
{
	namespace detail
	{
		constexpr Unicorn::Aux::Graphics::Colors::Color FromRgb(Unicorn::Aux::Graphics::Colors::Rgb<float> relative)
		{
			return
				{
					relative.R,
					relative.G,
					relative.B
				};
		}

		constexpr Unicorn::Aux::Graphics::Colors::Color FromR8G8B8(uint8_t red, uint8_t green, uint8_t blue)
		{
			return FromRgb(Unicorn::Aux::Graphics::Colors::Rgb<uint8_t>(red, green, blue));
		}
	}

	constexpr auto Black			= detail::FromR8G8B8(0x00, 0x00, 0x00);
	constexpr auto DogerBlue		= detail::FromR8G8B8(0x1E, 0x90, 0xFF);
	constexpr auto MediumSeaGreen	= detail::FromR8G8B8(0x3C, 0xB3, 0x71);
	constexpr auto LimeGreen		= detail::FromR8G8B8(0x32, 0xCD, 0x32);
	constexpr auto Tomato			= detail::FromR8G8B8(0xFF, 0x63, 0x47);
	constexpr auto WebOrange		= detail::FromR8G8B8(0xFF, 0xA5, 0x00);
	constexpr auto WebViolet		= detail::FromR8G8B8(0xEE, 0x82, 0xEE);
	constexpr auto Grey				= detail::FromR8G8B8(0x80, 0x80, 0x80);
}

#endif
