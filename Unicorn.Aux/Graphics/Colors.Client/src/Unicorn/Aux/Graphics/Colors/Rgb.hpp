#ifndef Unicorn_Aux_Graphics_Colors_Rgb_hpp
#define Unicorn_Aux_Graphics_Colors_Rgb_hpp

#include "detail/channel_traits.hpp"

namespace Unicorn
{
namespace Aux
{
namespace Graphics
{
namespace Colors
{
	template <typename T = float>
	struct Rgb
	{
		union
		{
			T RGB[3];
			struct
			{
				T R;
				T G;
				T B;
			};
		};

		constexpr Rgb() :
			R(), G(), B()
		{
		}

		constexpr Rgb(T r, T g, T b) :
			R(r), G(g), B(b)
		{
		}

		template <typename U>
		constexpr Rgb(const Rgb<U> &obj) :
			R(detail::channel_traits<T>::from(obj.R)),
			G(detail::channel_traits<T>::from(obj.G)),
			B(detail::channel_traits<T>::from(obj.B))
		{
		}

		constexpr T &operator[](size_t index)
		{
			return RGB[index];
		}

		constexpr const T &operator[](size_t index) const
		{
			return RGB[index];
		}
	};

	template <typename T = float>
	struct Rgba
	{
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
						T R;
						T G;
						T B;
					};
				};
				T A;
			};
		};

		constexpr Rgba() :
			RGB(), A()
		{
		}

		constexpr explicit Rgba(const Rgb<T> &rgb) :
			RGB(rgb), A(detail::channel_traits<T>::max)
		{
		}

		constexpr Rgba(const Rgb<T> &rgb, T a) :
			RGB(rgb), A(a)
		{
		}

		constexpr Rgba(T r, T g, T b, T a) :
			R(r), G(g), B(b), A(a)
		{
		}

		template <typename U>
		constexpr Rgba(const Rgba<U> &obj) :
			RGB(obj.RGB),
			A(detail::channel_traits<T>::from(obj.A))
		{
		}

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
}
}
}
}

#endif
