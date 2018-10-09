#ifndef Unicorn_Aux_Graphics_Colors_Bgr_hpp
#define Unicorn_Aux_Graphics_Colors_Bgr_hpp

#include "detail/channel_traits.hpp"

#include "Rgb.hpp"

namespace Unicorn::Aux::Graphics::Colors
{
	template <typename T = float>
	struct Bgr
	{
		using channel_type = T;

		union
		{
			T BGR[3];
			struct
			{
				T B;
				T G;
				T R;
			};
		};

		constexpr Bgr();
		constexpr Bgr(T b, T g, T r);

		template <typename U>
		constexpr Bgr(const Bgr<U> &obj);

		template <typename U>
		constexpr Bgr(const Rgb<U> &obj);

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

		constexpr T &operator[](size_t index)
		{
			return BGR[index];
		}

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
		B(B), G(g), R(r)
	{
		static_assert(sizeof(Bgr<T>) == 3*sizeof(T));
		static_assert(alignof(Bgr<T>) == alignof(T));
	}

	template <typename T>
	template <typename U>
	inline constexpr Bgr<T>::Bgr(const Bgr<U> &obj) :
		B(detail::channel_traits<T>::from(obj.B)),
		G(detail::channel_traits<T>::from(obj.G)),
		R(detail::channel_traits<T>::from(obj.R))
	{
		static_assert(sizeof(Bgr<T>) == 3*sizeof(T));
		static_assert(alignof(Bgr<T>) == alignof(T));
	}

	template <typename T>
	template <typename U>
	inline constexpr Bgr<T>::Bgr(const Rgb<U> &obj) :
		B(detail::channel_traits<T>::from(obj.B)),
		G(detail::channel_traits<T>::from(obj.G)),
		R(detail::channel_traits<T>::from(obj.R))
	{
		static_assert(sizeof(Bgr<T>) == 3*sizeof(T));
		static_assert(alignof(Bgr<T>) == alignof(T));
	}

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
						T B;
						T G;
						T R;
					};
				};
				T A;
			};
		};

		constexpr Bgra();
		constexpr explicit Bgra(const Bgr<T> &bgr);
		constexpr Bgra(const Bgr<T> &bgr, T a);
		constexpr Bgra(T b, T g, T r, T a);

		template <typename U>
		constexpr Bgra(const Bgra<U> &obj);

		template <typename U>
		constexpr Bgra(const Rgba<U> &obj);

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
			return Rgba(BGR, A);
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
	inline constexpr Bgra<T>::Bgra(const Bgr<T> &bgr) :
		BGR(bgr), A(detail::channel_traits<T>::max)
	{
		static_assert(sizeof(Bgra<T>) == 4*sizeof(T));
	}

	template <typename T>
	inline constexpr Bgra<T>::Bgra(const Bgr<T> &bgr, T a) :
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
	inline constexpr Bgra<T>::Bgra(const Bgra<U> &obj) :
		BGR(obj.BGR),
		A(detail::channel_traits<T>::from(obj.A))
	{
		static_assert(sizeof(Bgra<T>) == 4*sizeof(T));
	}

	template <typename T>
	template <typename U>
	inline constexpr Bgra<T>::Bgra(const Rgba<U> &obj) :
		BGR(obj.RGB),
		A(detail::channel_traits<T>::from(obj.A))
	{
		static_assert(sizeof(Bgra<T>) == 4*sizeof(T));
	}
}

#endif
