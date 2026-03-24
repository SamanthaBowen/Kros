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

#ifndef Kros_Aux_Graphics_Colors_Color_hpp
#define Kros_Aux_Graphics_Colors_Color_hpp

#include <boost/qvm/vec.hpp>
#include <boost/qvm/vec_access.hpp>

#include <Kros/Utils/Hash/hash.hpp>

namespace Kros::Aux::Graphics::Colors
{
	struct Colora;

	/*!
		\brief Represents an absolute and linear color.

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

		//! \brief Construct with Red, Green, and Blue equal to 0.
		constexpr Color();

		constexpr Color(float red, float green, float blue);

		/*!
			\brief Construct or explicit cast from Color with Alpha.

			This omits the Alpha channel.
		*/
		constexpr explicit Color(const Colora &color);

		inline Color(const boost::qvm::vec<float, 3> &obj) :
			Red(A0(obj)),
			Green(A1(obj)),
			Blue(A2(obj))
		{
		}

		explicit operator boost::qvm::vec<float, 3>() const;
		
		constexpr bool operator ==(const Color &rhs) const;
		constexpr bool operator !=(const Color &rhs) const;

		constexpr Color operator *(float rhs) const;
		constexpr Color operator /(float rhs) const;
		
		size_t hash_code() const;
	};

	//! \brief Similar to Color, but with an Opacity (Alpha) channel.
	struct Colora
	{
		float Red;
		float Green;
		float Blue;
		float Alpha;

		//! \brief Construct with Red, Green, Blue, and Alpha equal to 0.
		constexpr Colora() :
			Red(0), Green(0), Blue(0), Alpha(0)
		{
		}

		constexpr Colora(float red, float green, float blue, float alpha) :
			Red(red),
			Green(green),
			Blue(blue),
			Alpha(alpha)
		{
		}

		/*!
			\brief Construct or implicit cast from BGR color.

			Alpha is set to full opacity.
		*/
		constexpr Colora(const Color &color);

		constexpr Colora(const Color &color, float alpha);
		
		constexpr bool operator ==(const Colora &rhs) const;
		constexpr bool operator !=(const Colora &rhs) const;
		
		size_t hash_code() const;
		
		//! \brief Alpha blend the given color over this color.
		constexpr Colora Blend(Colora over) const;
	};

	inline constexpr Color::Color() :
		Red(0), Green(0), Blue(0)
	{
	}

	inline constexpr Color::Color(float red, float green, float blue) :
		Red(red),
		Green(green),
		Blue(blue)
	{
	}

	inline constexpr Color::Color(const Colora &color) :
		Red(color.Red), Green(color.Green), Blue(color.Blue)
	{
	}
	
	inline Color::operator boost::qvm::vec<float, 3>() const
	{
		return { Red, Green, Blue };
	}
		
	inline constexpr bool Color::operator ==(const Color &rhs) const
	{
		return
			(Red == rhs.Red) and
			(Green == rhs.Green) and
			(Blue == rhs.Blue);
	}
	
	inline constexpr bool Color::operator !=(const Color &rhs) const
	{
		return
			(Red != rhs.Red) or
			(Green != rhs.Green) or
			(Blue != rhs.Blue);
	}
	
	inline constexpr Color Color::operator *(float rhs) const
	{
		return
			{
				Red * rhs,
				Green * rhs,
				Blue * rhs
			};
	}

	inline constexpr Color Color::operator /(float rhs) const
	{
		return
			{
				Red / rhs,
				Green / rhs,
				Blue / rhs
			};
	}

	inline size_t Color::hash_code() const
	{
		return Utils::combined_hash(Red, Green, Blue);
	}
	
	inline constexpr Colora::Colora(const Color &color) :
		Colora(color, 1.0)
	{
	}
	
	inline constexpr Colora::Colora(const Color &color, float alpha) :
		Red(color.Red),
		Green(color.Green),
		Blue(color.Blue),
		Alpha(alpha)
	{
	}
	
	inline constexpr bool Colora::operator ==(const Colora &rhs) const
	{
		return
			(Red == rhs.Red) and
			(Green == rhs.Green) and
			(Blue == rhs.Blue) and
			(Alpha == rhs.Alpha);
	}
	
	inline constexpr bool Colora::operator !=(const Colora &rhs) const
	{
		return
			(Red != rhs.Red) or
			(Green != rhs.Green) or
			(Blue != rhs.Blue) or
			(Alpha != rhs.Alpha);
	}
	
	inline size_t Colora::hash_code() const
	{
		return Utils::combined_hash(Red, Green, Blue, Alpha);
	}
	
	inline constexpr Colora Colora::Blend(Colora over) const
	{
		Colora out;
		
		// https://en.wikipedia.org/wiki/Alpha_compositing#Alpha_blending
		out.Alpha = over.Alpha + (1.0 - over.Alpha) * Alpha;
		out.Red = (over.Alpha * over.Red + (1.0 - over.Alpha) * Alpha * Red)/out.Alpha;
		out.Green = (over.Alpha * over.Green + (1.0 - over.Alpha) * Alpha * Green)/out.Alpha;
		out.Blue = (over.Alpha * over.Blue + (1.0 - over.Alpha) * Alpha * Blue)/out.Alpha;
		
		return out;
	}
}

namespace std
{
	template <>
	struct hash<Kros::Aux::Graphics::Colors::Color>
	{
		inline size_t operator ()(const Kros::Aux::Graphics::Colors::Color &obj)
		{
			return obj.hash_code();
		}
	};
	
	template <>
	struct hash<Kros::Aux::Graphics::Colors::Colora>
	{
		inline size_t operator ()(const Kros::Aux::Graphics::Colors::Colora &obj)
		{
			return obj.hash_code();
		}
	};
}

#endif
