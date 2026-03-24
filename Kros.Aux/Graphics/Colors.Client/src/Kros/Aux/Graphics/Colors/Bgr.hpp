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

#ifndef Kros_Aux_Graphics_Colors_Bgr_hpp
#define Kros_Aux_Graphics_Colors_Bgr_hpp

#include "detail/channel_traits.hpp"
#include "Rgb.hpp"

namespace Kros::Aux::Graphics::Colors
{
	/*!
		\brief Represents a color space dependent color encoded as BGR (Blue, Green, and Red).

		For unsigned integer types, channel values range from the minimum value (0) to the maximum value.
		For floating-point types, channel values fit the range [0, 1].

		\tparam T The color channel scalar type.
	*/
	template <typename T = float>
	struct Bgr
	{
		using channel_type = T;

		union
		{
			T BGR[3];
			struct
			{
				T B;	//!< Blue
				T G;	//!< Green
				T R;	//!< Red
			};
		};

		//! \brief Construct with uninitialized values.
		constexpr Bgr();

		/*!
			\brief Construct with given Blue, Green, and Red values.

			\param b Blue
			\param g Green
			\param r Red
		*/
		constexpr Bgr(T b, T g, T r);

		template <typename U>
		constexpr Bgr(Bgr<U> obj);

		template <typename U>
		constexpr Bgr(Rgb<U> obj);

		template <typename U>
		constexpr operator Rgb<U>() const
		{
			return
				Rgb<U>
				(
					detail::channel_traits<U>::from(R),
					detail::channel_traits<U>::from(G),
					detail::channel_traits<U>::from(B)
				);
		}

		constexpr operator Rgb<T>() const
		{
			return Rgb<T>(R, G, B);
		}

		/*!
			\brief Access channel value.

			[0] = Blue
			[1] = Green
			[2] = Red
		*/
		constexpr T &operator[](size_t index)
		{
			return BGR[index];
		}

		/*!
			\brief Access channel value.

			[0] = Blue
			[1] = Green
			[2] = Red
		*/
		constexpr const T &operator[](size_t index) const
		{
			return BGR[index];
		}
	};

	template <typename T>
	inline constexpr Bgr<T>::Bgr() :
		B(), G(), R()
	{
		static_assert(sizeof(Bgr<T>) == 3*sizeof(T));
		static_assert(alignof(Bgr<T>) == alignof(T));
	}

	template <typename T>
	inline constexpr Bgr<T>::Bgr(T b, T g, T r) :
		B(b), G(g), R(r)
	{
		static_assert(sizeof(Bgr<T>) == 3*sizeof(T));
		static_assert(alignof(Bgr<T>) == alignof(T));
	}

	template <typename T>
	template <typename U>
	inline constexpr Bgr<T>::Bgr(Bgr<U> obj) :
		B(detail::channel_traits<T>::from(obj.B)),
		G(detail::channel_traits<T>::from(obj.G)),
		R(detail::channel_traits<T>::from(obj.R))
	{
		static_assert(sizeof(Bgr<T>) == 3*sizeof(T));
		static_assert(alignof(Bgr<T>) == alignof(T));
	}

	template <typename T>
	template <typename U>
	inline constexpr Bgr<T>::Bgr(Rgb<U> obj) :
		B(detail::channel_traits<T>::from(obj.B)),
		G(detail::channel_traits<T>::from(obj.G)),
		R(detail::channel_traits<T>::from(obj.R))
	{
		static_assert(sizeof(Bgr<T>) == 3*sizeof(T));
		static_assert(alignof(Bgr<T>) == alignof(T));
	}

	/*!
		\brief Represents a color space dependent color encoded as Blue, Green, Red, and Alpha.

		Similar to Bgr, but with an Opacity (Alpha) channel.

		\tparam T The color channel scalar type.
	*/
	template <typename T = float>
	struct Bgra
	{
		using channel_type = T;

		union
		{
			T BGRA[4];
			struct
			{
				union
				{
					Bgr<T> BGR;
					struct
					{
						T B;	//!< Blue
						T G;	//!< Green
						T R;	//!< Red
					};
				};
				T A;	//!< Alpha
			};
		};

		//! \brief Construct with uninitialized values.
		constexpr Bgra();

		/*!
			\brief Construct or explicit cast from BGR color.

			Alpha is set to full opacity.
		*/
		constexpr explicit Bgra(Bgr<T> bgr);

		constexpr Bgra(Bgr<T> bgr, T a);
		constexpr Bgra(T b, T g, T r, T a);

		template <typename U>
		constexpr Bgra(Bgra<U> obj);

		template <typename U>
		constexpr Bgra(Rgba<U> obj);

		template <typename U>
		constexpr operator Rgba<U>() const
		{
			return
				Rgba<U>
				(
					BGR,
					detail::channel_traits<U>::from(A)
				);
		}

		constexpr operator Rgba<T>() const
		{
			return Rgba<T>(BGR, A);
		}

		constexpr explicit operator Bgr<T>() const
		{
			return BGR;
		}

		constexpr T &operator[](size_t index)
		{
			return BGRA[index];
		}

		constexpr const T &operator[](size_t index) const
		{
			return BGRA[index];
		}
	};

	template <typename T>
	inline constexpr Bgra<T>::Bgra() :
		BGR(), A()
	{
		static_assert(sizeof(Bgra<T>) == 4*sizeof(T));
	}

	template <typename T>
	inline constexpr Bgra<T>::Bgra(Bgr<T> bgr) :
		BGR(bgr), A(detail::channel_traits<T>::max)
	{
		static_assert(sizeof(Bgra<T>) == 4*sizeof(T));
	}

	template <typename T>
	inline constexpr Bgra<T>::Bgra(Bgr<T> bgr, T a) :
		BGR(bgr), A(a)
	{
		static_assert(sizeof(Bgra<T>) == 4*sizeof(T));
	}

	template <typename T>
	inline constexpr Bgra<T>::Bgra(T b, T g, T r, T a) :
		B(b), G(g), R(r), A(a)
	{
		static_assert(sizeof(Bgra<T>) == 4*sizeof(T));
	}

	template <typename T>
	template <typename U>
	inline constexpr Bgra<T>::Bgra(Bgra<U> obj) :
		BGR(obj.BGR),
		A(detail::channel_traits<T>::from(obj.A))
	{
		static_assert(sizeof(Bgra<T>) == 4*sizeof(T));
	}

	template <typename T>
	template <typename U>
	inline constexpr Bgra<T>::Bgra(Rgba<U> obj) :
		BGR(obj.RGB),
		A(detail::channel_traits<T>::from(obj.A))
	{
		static_assert(sizeof(Bgra<T>) == 4*sizeof(T));
	}
}

#endif
