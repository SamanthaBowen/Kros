#ifndef Unicorn_Aux_Graphics_Colors_detail_color_model_traits_hpp
#define Unicorn_Aux_Graphics_Colors_detail_color_model_traits_hpp

#include "../CieXYZ.hpp"
#include "../Rgb.hpp"

namespace Unicorn
{
namespace Aux
{
namespace Graphics
{
namespace Colors
{
namespace detail
{
	template <typename T>
	struct color_model_traits;

	template <>
	struct color_model_traits<CieXYZ>
	{
		using with_alpha = CieXYZa;
		using without_alpha = CieXYZ;
	};

	template <>
	struct color_model_traits<CieXYZa>
	{
		using with_alpha = CieXYZa;
		using without_alpha = CieXYZ;
	};

	template <typename U>
	struct color_model_traits<Rgb<U>>
	{
		using with_alpha = Rgba<U>;
		using without_alpha = Rgb<U>;
	};

	template <typename U>
	struct color_model_traits<Rgba<U>>
	{
		using with_alpha = Rgba<U>;
		using without_alpha = Rgb<U>;
	};
}
}
}
}
}

#endif
