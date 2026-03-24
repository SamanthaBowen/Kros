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

#ifndef Kros_XrUi_Scenes_Elements_ElementTraites_Pixel_hpp
#define Kros_XrUi_Scenes_Elements_ElementTraites_Pixel_hpp

#include <Kros/Aux/Graphics/Colors/Color.hpp>
#include <Kros/Aux/Graphics/Colors/Rgb.hpp>

#include "../Attribute.hpp"
#include "../ElementFormat.hpp"
#include "../ElementTraits.hpp"

namespace Kros::XrUi::Scenes
{
	template <>
	struct StructTraits<Aux::Graphics::Colors::Color>
	{
		inline static const std::array<StructFormatField, 3> Fields
		{
			StructFormatField { Attribute::Red, &Aux::Graphics::Colors::Color::Red },
			StructFormatField { Attribute::Green, &Aux::Graphics::Colors::Color::Green },
			StructFormatField { Attribute::Blue, &Aux::Graphics::Colors::Color::Blue }
		};
	};

	template <>
	struct StructTraits<Aux::Graphics::Colors::Colora>
	{
		inline static const std::array<StructFormatField, 4> Fields
		{
			StructFormatField { Attribute::Red, &Aux::Graphics::Colors::Colora::Red },
			StructFormatField { Attribute::Green, &Aux::Graphics::Colors::Colora::Green },
			StructFormatField { Attribute::Blue, &Aux::Graphics::Colors::Colora::Blue },
			StructFormatField { Attribute::Alpha, &Aux::Graphics::Colors::Colora::Alpha }
		};
	};

	template <typename T>
	struct StructTraits<Aux::Graphics::Colors::Rgb<T>>
	{
		inline static const std::array<StructFormatField, 3> Fields
		{
			StructFormatField { Attribute::Red, &Aux::Graphics::Colors::Rgb<T>::R },
			StructFormatField { Attribute::Green, &Aux::Graphics::Colors::Rgb<T>::G },
			StructFormatField { Attribute::Blue, &Aux::Graphics::Colors::Rgb<T>::B }
		};
	};

	template <typename T>
	struct StructTraits<Aux::Graphics::Colors::Rgba<T>>
	{
		inline static const std::array<StructFormatField, 4> Fields
		{
			StructFormatField { Attribute::Red, &Aux::Graphics::Colors::Rgba<T>::R },
			StructFormatField { Attribute::Green, &Aux::Graphics::Colors::Rgba<T>::G },
			StructFormatField { Attribute::Blue, &Aux::Graphics::Colors::Rgba<T>::B },
			StructFormatField { Attribute::Alpha, &Aux::Graphics::Colors::Rgba<T>::A }
		};
	};
}

#endif
