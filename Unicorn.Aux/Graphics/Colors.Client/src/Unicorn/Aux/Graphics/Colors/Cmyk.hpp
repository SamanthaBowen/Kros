#ifndef Unicorn_Aux_Graphics_Colors_Cmyk_hpp
#define Unicorn_Aux_Graphics_Colors_Cmyk_hpp

#include "detail/channel_traits.hpp"
#include "Rgb.hpp"

namespace Unicorn::Aux::Graphics::Colors
{
	template <typename T = float>
	struct Cmyk
	{
		using channel_type = T;

		union
		{
			T CMYK[4];
			struct
			{
				T C;
				T M;
				T Y;
				T K;
			};
		};

		constexpr Cmyk() :
			C(), M(), Y(), K()
		{
		}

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

		constexpr T &operator[](size_t index)
		{
			return CMYK[index];
		}

		constexpr const T &operator[](size_t index) const
		{
			return CMYK[index];
		}
	};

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
						T C;
						T M;
						T Y;
						T K;
					};
				};
				T A;
			};
		};

		constexpr Cmyka() :
			CMYK(), A()
		{
		}

		constexpr explicit Cmyka(const Cmyk<T> &cmyk) :
			CMYK(cmyk), A(detail::channel_traits<T>::max)
		{
		}

		constexpr Cmyka(const Cmyk<T> &cmyk, T a) :
			CMYK(cmyk), A(a)
		{
		}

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
