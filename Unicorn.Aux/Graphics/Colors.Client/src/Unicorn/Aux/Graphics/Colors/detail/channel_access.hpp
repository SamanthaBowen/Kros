#ifndef Unicorn_Aux_Graphics_Colors_detail_channel_access_hpp
#define Unicorn_Aux_Graphics_Colors_detail_channel_access_hpp

#include <type_traits>
#include <limits>

#include "../CieXYZ.hpp"
#include "../Rgb.hpp"
#include "../Bgr.hpp"
#include "../Cmyk.hpp"
#include "channel.hpp"

namespace Unicorn::Aux::Graphics::Colors::detail
{
	template <typename T>
	inline channel<const one> A(const Rgb<T> &rgb)
	{
		return one();
	}

	template <typename T>
	inline channel<T> A(Rgba<T> &rgba)
	{
		return rgba.A;
	}

	template <typename T>
	inline channel<const T> A(const Rgba<T> &rgba)
	{
		return rgba.A;
	}

	template <typename T>
	inline channel<const one> A(const Bgr<T> &bgr)
	{
		return one();
	}

	template <typename T>
	inline channel<T> A(Bgra<T> &bgra)
	{
		return bgra.A;
	}

	template <typename T>
	inline channel<const T> A(const Bgra<T> &bgra)
	{
		return bgra.A;
	}

	template <typename T>
	inline channel<one> A(Cmyk<T> &cmyk)
	{
		return one();
	}

	template <typename T>
	inline channel<const one> A(const Cmyk<T> &cmyk)
	{
		return one();
	}

	template <typename T>
	inline channel<T> A(Cmyka<T> &cmyka)
	{
		return cmyka.A;
	}

	template <typename T>
	inline channel<const T> A(const Cmyka<T> &cmyka)
	{
		return cmyka.A;
	}

	inline channel<one> A(CieXYZ &xyz)
	{
		return one();
	}

	inline channel<const one> A(const CieXYZ &xyz)
	{
		return one();
	}

	inline channel<float> A(CieXYZa &xyza)
	{
		return xyza.A;
	}

	inline channel<const float> A(const CieXYZa &xyza)
	{
		return xyza.A;
	}
}

#endif
