#ifndef Kros_XrUi_Scenes_Elements_Pixel_hpp
#define Kros_XrUi_Scenes_Elements_Pixel_hpp

#include <Kros/Aux/Graphics/Colors/Color.hpp>
#include <Kros/Aux/Graphics/Colors/Rgb.hpp>

#include "Attribute.hpp"
#include "ElementTraits.hpp"

namespace Kros::XrUi::Scenes
{
	extern Attribute Red, Green, Blue, Alpha;
	extern Attribute Depth, Stencil;

	template <>
	struct ElementFieldsTraits<Aux::Graphics::Colors::Color>
	{
		inline static std::array<ElementFormatField, 3> Fields
		{
			ElementFormatField { &Aux::Graphics::Colors::Color::Red, Red },
			ElementFormatField { &Aux::Graphics::Colors::Color::Green, Green },
			ElementFormatField { &Aux::Graphics::Colors::Color::Blue, Blue }
		};
	};

	template <>
	struct ElementFieldsTraits<Aux::Graphics::Colors::Colora>
	{
		inline static std::array<ElementFormatField, 4> Fields
		{
			ElementFormatField { &Aux::Graphics::Colors::Colora::Red, Red },
			ElementFormatField { &Aux::Graphics::Colors::Colora::Green, Green },
			ElementFormatField { &Aux::Graphics::Colors::Colora::Blue, Blue },
			ElementFormatField { &Aux::Graphics::Colors::Colora::Alpha, Alpha }
		};
	};

	template <typename T>
	struct ElementFieldsTraits<Aux::Graphics::Colors::Rgb<T>>
	{
		inline static std::array<ElementFormatField, 3> Fields
		{
			ElementFormatField { &Aux::Graphics::Colors::Rgb<T>::R, Red },
			ElementFormatField { &Aux::Graphics::Colors::Rgb<T>::G, Green },
			ElementFormatField { &Aux::Graphics::Colors::Rgb<T>::B, Blue }
		};
	};

	template <typename T>
	struct ElementFieldsTraits<Aux::Graphics::Colors::Rgba<T>>
	{
		inline static std::array<ElementFormatField, 4> Fields
		{
			ElementFormatField { &Aux::Graphics::Colors::Rgba<T>::R, Red },
			ElementFormatField { &Aux::Graphics::Colors::Rgba<T>::G, Green },
			ElementFormatField { &Aux::Graphics::Colors::Rgba<T>::B, Blue },
			ElementFormatField { &Aux::Graphics::Colors::Rgba<T>::A, Alpha }
		};
	};
}

#endif
