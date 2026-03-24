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

#ifndef Kros_Aux_Graphics_Colors_Cmyk_hpp
#define Kros_Aux_Graphics_Colors_Cmyk_hpp

#include "detail/channel_traits.hpp"
#include "Rgb.hpp"

namespace Kros::Aux::Graphics::Colors
{
	/*!
		\brief Represents a color space dependent color encoded as CMYK (Cyan, Magenta, Yellow, and Key).

		For unsigned integer types, channel values range from the minimum value (0) to the maximum value.
		For floating-point types, channel values fit the range [0, 1].

		\tparam T The color channel scalar type.
	*/
	template <typename T = float>
	struct Cmyk
	{
		using channel_type = T;

		union
		{
			T CMYK[4];
			struct
			{
				T C;	//!< Cyan
				T M;	//!< Magent
				T Y;	//!< Yellow
				T K;	//!< Key
			};
		};

		//! \brief Construct with uninitialized values.
		constexpr Cmyk() :
			C(), M(), Y(), K()
		{
		}

		/*!
			\brief Construct with given Cyan, Magenta, Yellow, and Key values.

			\param c Cyan
			\param m Magent
			\param y Yellow
			\param k Key
		*/
		constexpr Cmyk(T c, T m, T y, T k) :
			C(c), M(m), Y(y), K(k)
		{
		}

		constexpr Cmyk(const Rgb<float> &rgb)
		{
			// K = 1 - max(R, G, B)
			// C = (1 - R - K) / (1 - K)
			// M = (1 - G - K) / (1 - K)
			// Y = (1 - B - K) / (1 - K)

			float k = 1.0 - std::max(std::max(rgb.R, rgb.G), rgb.B);
			K = detail::channel_traits<T>::max * k;
			C = detail::channel_traits<T>::max * (1.0 - rgb.R - k) / (1 - k);
			M = detail::channel_traits<T>::max * (1.0 - rgb.G - k) / (1 - k);
			Y = detail::channel_traits<T>::max * (1.0 - rgb.B - k) / (1 - k);
		}

		constexpr operator Rgb<float>() const
		{
			// R = (1 - C) * (1 - K)
			// G = (1 - M) * (1 - K)
			// B = (1 - Y) * (1 - K)

			return
				{
					(float(detail::channel_traits<T>::max - C)/detail::channel_traits<T>::max) *
					(float(detail::channel_traits<T>::max - K)/detail::channel_traits<T>::max),
					(float(detail::channel_traits<T>::max - M)/detail::channel_traits<T>::max) *
					(float(detail::channel_traits<T>::max - K)/detail::channel_traits<T>::max),
					(float(detail::channel_traits<T>::max - Y)/detail::channel_traits<T>::max) *
					(float(detail::channel_traits<T>::max - K)/detail::channel_traits<T>::max),
				};
		}

		template <typename U>
		constexpr operator Rgb<U>() const
		{
			return Rgb<float>(*this);
		}

		/*!
			\brief Access channel value.

			[0] = Cyan
			[1] = Magenta
			[2] = Yellow
			[3] = Key
		*/
		constexpr T &operator[](size_t index)
		{
			return CMYK[index];
		}

		/*!
			\brief Access channel value.

			[0] = Cyan
			[1] = Magenta
			[2] = Yellow
			[3] = Key
		*/
		constexpr const T &operator[](size_t index) const
		{
			return CMYK[index];
		}
	};

	/*!
		\brief Represents a color space dependent color encoded as Cyan, Magenta, Yellow, Key, and Alpha.

		Similar to Cmyk, but with an Opacity (Alpha) channel.

		\tparam T The color channel scalar type.
	*/
	template <typename T = float>
	struct Cmyka
	{
		using channel_type = T;

		union
		{
			T CMYKA[5];
			struct
			{
				union
				{
					Cmyk<T> CMYK;
					struct
					{
						T C;	//!< Cyan
						T M;	//!< Magenta
						T Y;	//!< Yellow
						T K;	//!< Key
					};
				};
				T A;	//!< Alpha
			};
		};

		//! \brief Construct with uninitialized values.
		constexpr Cmyka() :
			CMYK(), A()
		{
		}

		/*!
			\brief Construct or explicit cast from CMYK color.

			Alpha is set to full opacity.
		*/
		constexpr explicit Cmyka(const Cmyk<T> &cmyk) :
			CMYK(cmyk), A(detail::channel_traits<T>::max)
		{
		}

		constexpr Cmyka(const Cmyk<T> &cmyk, T a) :
			CMYK(cmyk), A(a)
		{
		}

		/*!
			\brief Construct with given Cyan, Magenta, Yellow, Key, and Alpha values.

			\param c Cyan
			\param m Magent
			\param y Yellow
			\param k Key
			\param a Alpha
		*/
		constexpr Cmyka(T c, T m, T y, T k, T a) :
			C(c), M(m), Y(y), K(k), A(a)
		{
		}

		template <typename U>
		constexpr Cmyka(const Rgba<U> &rgba) :
			CMYK(rgba.RGB),
			A(detail::channel_traits<T>::template from<U>(rgba.A))
		{
		}

		template <typename U>
		constexpr operator Rgba<U>() const
		{
			return { Rgb<U>(CMYK), detail::channel_traits<T>::template to<U>(A) };
		}

		constexpr explicit operator Cmyk<T>() const
		{
			return CMYK;
		}

		constexpr T &operator[](size_t index)
		{
			return CMYKA[index];
		}

		constexpr const T &operator[](size_t index) const
		{
			return CMYKA[index];
		}
	};
}

#endif
