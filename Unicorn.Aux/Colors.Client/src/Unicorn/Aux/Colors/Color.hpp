#ifndef Unicorn_Aux_Colors_Color_hpp
#define Unicorn_Aux_Colors_Color_hpp

#include <boost/qvm/vec.hpp>
#include <boost/qvm/vec_access.hpp>

namespace Unicorn
{
namespace Aux
{
namespace Colors
{
	/*!
		\brief A universal, absolute, and linear color.

		Values where Red, Green, and Blue are each within the range of [0, 1] correlate to sRGB values (except for sRGB's usual gamma correction).
		This means Color(1, 0, 0) == sRGB(1, 0, 0), Color(0, 1, 0) == sRGB(0, 1, 0), and Color(0, 0, 1) == sRGB(0, 0, 1).
		However, Color and sRGB are not equivalent for RGB values between 0 and 1.
		Color and sRGB also use the same D65 reference white point.
		However, Color can be set to values outside of the sRGB gamut.
	*/
	struct Color
	{
		float Red;
		float Green;
		float Blue;

		constexpr Color(float red, float green, float blue) :
			Red(red),
			Green(green),
			Blue(blue)
		{
		}

		inline Color(const boost::qvm::vec<float, 3> &obj) :
			Red(A0(obj)),
			Green(A1(obj)),
			Blue(A2(obj))
		{
		}

		inline explicit operator boost::qvm::vec<float, 3>() const
		{
			return {Red, Green, Blue};
		}
	};

	struct Colora
	{
		float Red;
		float Green;
		float Blue;
		float Alpha;

		constexpr Colora(float red, float green, float blue, float alpha) :
			Red(red),
			Green(green),
			Blue(blue),
			Alpha(alpha)
		{
		}

		constexpr Colora(const Color &color, float alpha) :
			Red(color.Red),
			Green(color.Green),
			Blue(color.Blue),
			Alpha(alpha)
		{
		}
	};
}
}
}

#endif
