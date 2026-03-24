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

#ifndef Kros_Aux_Graphics_Colors_Hsl_hpp
#define Kros_Aux_Graphics_Colors_Hsl_hpp

namespace Kros::Aux::Graphics::Colors
{
	/*!
		\brief Represents a color space dependent color encoded as HSL (Hue, Saturation, and Lightness).

		For unsigned integer types, channel values range from the minimum value (0) to the maximum value.
		For floating-point types, channel values fit the range [0, 1].

		\tparam T The color channel scalar type.
	*/
	template <typename T = float>
	struct Hsl
	{
		using channel_type = T;

		union
		{
			T HSL[3];
			struct
			{
				T H;	//!< Hue
				T S;	//!< Saturation
				T L;	//!< Lightness
			};
		};

		/*!
			\brief Access channel value.

			[0] = Hue
			[1] = Saturation
			[2] = Lightness
		*/
		constexpr T &operator[](size_t index)
		{
			return HSL[index];
		}

		/*!
			\brief Access channel value.

			[0] = Hue
			[1] = Saturation
			[2] = Lightness
		*/
		constexpr const T &operator[](size_t index) const
		{
			return HSL[index];
		}
	};

	//! \brief Similar to Hsl, but with an Opacity (Alpha) channel.
	template <typename T = float>
	struct Hsla
	{
		using channel_type = T;

		union
		{
			T HSLA[4];
			struct
			{
				union
				{
					Hsl<T> HSL;
					struct
					{
						T H;	//!< Hue
						T S;	//!< Saturation
						T L;	//!< Lightness
					};
				};
				T A;	//!< Alpha
			};
		};

		constexpr T &operator[](size_t index)
		{
			return HSLA[index];
		}

		constexpr const T &operator[](size_t index) const
		{
			return HSLA[index];
		}
	};
}

#endif
