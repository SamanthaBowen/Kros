#ifndef Kros_XrUi_Scenes_Elements_Pixel_hpp
#define Kros_XrUi_Scenes_Elements_Pixel_hpp

#include <Kros/Aux/Graphics/Colors/Color.hpp>
#include <Kros/Aux/Graphics/Colors/Rgb.hpp>

#include "Attribute.hpp"
#include "ElementFormat.hpp"

namespace Kros::XrUi::Scenes
{
	template <>
	struct ElementTraits<Aux::Graphics::Colors::Color>
	{
		inline static const std::array<ElementFormatField, 3> Fields
		{
			ElementFormatField { Attribute::Red, &Aux::Graphics::Colors::Color::Red },
			ElementFormatField { Attribute::Green, &Aux::Graphics::Colors::Color::Green },
			ElementFormatField { Attribute::Blue, &Aux::Graphics::Colors::Color::Blue }
		};
	};

	template <>
	struct ElementTraits<Aux::Graphics::Colors::Colora>
	{
		inline static const std::array<ElementFormatField, 4> Fields
		{
			ElementFormatField { Attribute::Red, &Aux::Graphics::Colors::Colora::Red },
			ElementFormatField { Attribute::Green, &Aux::Graphics::Colors::Colora::Green },
			ElementFormatField { Attribute::Blue, &Aux::Graphics::Colors::Colora::Blue },
			ElementFormatField { Attribute::Alpha, &Aux::Graphics::Colors::Colora::Alpha }
		};
	};

	template <typename T>
	struct ElementTraits<Aux::Graphics::Colors::Rgb<T>>
	{
		inline static const std::array<ElementFormatField, 3> Fields
		{
			ElementFormatField { Attribute::Red, &Aux::Graphics::Colors::Rgb<T>::R },
			ElementFormatField { Attribute::Green, &Aux::Graphics::Colors::Rgb<T>::G },
			ElementFormatField { Attribute::Blue, &Aux::Graphics::Colors::Rgb<T>::B }
		};
	};

	template <typename T>
	struct ElementTraits<Aux::Graphics::Colors::Rgba<T>>
	{
		inline static const std::array<ElementFormatField, 4> Fields
		{
			ElementFormatField { Attribute::Red, &Aux::Graphics::Colors::Rgba<T>::R },
			ElementFormatField { Attribute::Green, &Aux::Graphics::Colors::Rgba<T>::G },
			ElementFormatField { Attribute::Blue, &Aux::Graphics::Colors::Rgba<T>::B },
			ElementFormatField { Attribute::Alpha, &Aux::Graphics::Colors::Rgba<T>::A }
		};
	};
}

#endif
