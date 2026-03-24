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

#ifndef Kros_Aux_Graphics_Colors_Rgb_hpp
#define Kros_Aux_Graphics_Colors_Rgb_hpp

#include "detail/channel_traits.hpp"

namespace Kros::Aux::Graphics::Colors
{
	/*!
		\brief Represents a color space dependent color encoded as RGB (Red, Green, and Blue).

		For unsigned integer types, channel values range from the minimum value (0) to the maximum value.
		For floating-point types, channel values fit the range [0, 1].

		\tparam T The color channel scalar type.
	*/
	template <typename T = float>
	struct Rgb
	{
		using channel_type = T;

		union
		{
			T RGB[3];
			struct
			{
				T R;	//!< Red
				T G;	//!< Green
				T B;	//!< Blue
			};
		};

		//! \brief Construct with uninitialized value.
		constexpr Rgb();

		/*!
			\brief Construct with given Red, Green, and Blue values.

			\param r Red
			\param g Green
			\param b Blue
		*/
		constexpr Rgb(T r, T g, T b);

		template <typename U>
		constexpr Rgb(Rgb<U> obj);

		/*!
			\brief Access channel value.

			[0] = Red
			[1] = Green
			[2] = Blue
		*/
		constexpr T &operator[](size_t index)
		{
			return RGB[index];
		}

		/*!
			\brief Access channel value.

			[0] = Red
			[1] = Green
			[2] = Blue
		*/
		constexpr const T &operator[](size_t index) const
		{
			return RGB[index];
		}
	};

	template <typename T>
	inline constexpr Rgb<T>::Rgb() :
		R(), G(), B()
	{
		static_assert(sizeof(Rgb<T>) == 3*sizeof(T));
	}

	template <typename T>
	inline constexpr Rgb<T>::Rgb(T r, T g, T b) :
		R(r), G(g), B(b)
	{
		static_assert(sizeof(Rgb<T>) == 3*sizeof(T));
	}

	template <typename T>
	template <typename U>
	inline constexpr Rgb<T>::Rgb(Rgb<U> obj) :
		R(detail::channel_traits<T>::from(obj.R)),
		G(detail::channel_traits<T>::from(obj.G)),
		B(detail::channel_traits<T>::from(obj.B))
	{
		static_assert(sizeof(Rgb<T>) == 3*sizeof(T));
	}

	/*!
		\brief Represents a color space dependent color encoded as Red, Green, Blue, and Alpha.

		Similar to Rgb, but with an Opacity (Alpha) channel.

		\tparam T The color channel scalar type.
	*/
	template <typename T = float>
	struct Rgba
	{
		using channel_type = T;

		union
		{
			T RGBA[4];
			struct
			{
				union
				{
					Rgb<T> RGB;
					struct
					{
						T R;	//!< Red
						T G;	//!< Green
						T B;	//!< Blue
					};
				};
				T A;	//!< Alpha
			};
		};

		//! \brief Construct with uninitialized value.
		constexpr Rgba();

		constexpr explicit Rgba(Rgb<T> rgb);
		constexpr Rgba(Rgb<T> rgb, T a);

		/*!
			\brief Construct with given Red, Green, Blue, and Alpha values.

			\param r Red
			\param g Green
			\param b Blue
			\param a Alpha
		*/
		constexpr Rgba(T r, T g, T b, T a);

		template <typename U>
		constexpr Rgba(Rgba<U> obj);

		constexpr explicit operator Rgb<T>() const
		{
			return RGB;
		}

		constexpr T &operator[](size_t index)
		{
			return RGBA[index];
		}

		constexpr const T &operator[](size_t index) const
		{
			return RGBA[index];
		}
	};

	template <typename T>
	inline constexpr Rgba<T>::Rgba() :
		RGB(), A()
	{
		static_assert(sizeof(Rgba<T>) == 4*sizeof(T));
	}

	template <typename T>
	inline constexpr Rgba<T>::Rgba(Rgb<T> rgb) :
		RGB(rgb), A(detail::channel_traits<T>::max)
	{
		static_assert(sizeof(Rgba<T>) == 4*sizeof(T));
	}

	template <typename T>
	inline constexpr Rgba<T>::Rgba(Rgb<T> rgb, T a) :
		RGB(rgb), A(a)
	{
		static_assert(sizeof(Rgba<T>) == 4*sizeof(T));
	}

	template <typename T>
	inline constexpr Rgba<T>::Rgba(T r, T g, T b, T a) :
		R(r), G(g), B(b), A(a)
	{
		static_assert(sizeof(Rgba<T>) == 4*sizeof(T));
	}

	template <typename T>
	template <typename U>
	inline constexpr Rgba<T>::Rgba(Rgba<U> obj) :
		RGB(obj.RGB),
		A(detail::channel_traits<T>::from(obj.A))
	{
		static_assert(sizeof(Rgba<T>) == 4*sizeof(T));
	}
}

#endif
