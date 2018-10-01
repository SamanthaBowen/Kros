#ifndef Unicorn_Aux_Graphics_Colors_Rgb_hpp
#define Unicorn_Aux_Graphics_Colors_Rgb_hpp

#include "detail/channel_traits.hpp"

namespace Unicorn::Aux::Graphics::Colors
{
	template <typename T = float>
	struct Rgb
	{
		using channel_type = T;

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

		constexpr Rgb();
		constexpr Rgb(T r, T g, T b);

		template <typename U>
		constexpr Rgb(const Rgb<U> &obj);

		constexpr T &operator[](size_t index)
		{
			return RGB[index];
		}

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
	inline constexpr Rgb<T>::Rgb(const Rgb<U> &obj) :
		R(detail::channel_traits<T>::from(obj.R)),
		G(detail::channel_traits<T>::from(obj.G)),
		B(detail::channel_traits<T>::from(obj.B))
	{
		static_assert(sizeof(Rgb<T>) == 3*sizeof(T));
	}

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
						T R;
						T G;
						T B;
					};
				};
				T A;
			};
		};

		constexpr Rgba();
		constexpr explicit Rgba(const Rgb<T> &rgb);
		constexpr Rgba(const Rgb<T> &rgb, T a);
		constexpr Rgba(T r, T g, T b, T a);

		template <typename U>
		constexpr Rgba(const Rgba<U> &obj);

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
	inline constexpr Rgba<T>::Rgba(const Rgb<T> &rgb) :
		RGB(rgb), A(detail::channel_traits<T>::max)
	{
		static_assert(sizeof(Rgba<T>) == 4*sizeof(T));
	}

	template <typename T>
	inline constexpr Rgba<T>::Rgba(const Rgb<T> &rgb, T a) :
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
	inline constexpr Rgba<T>::Rgba(const Rgba<U> &obj) :
		RGB(obj.RGB),
		A(detail::channel_traits<T>::from(obj.A))
	{
		static_assert(sizeof(Rgba<T>) == 4*sizeof(T));
	}
}

#endif
