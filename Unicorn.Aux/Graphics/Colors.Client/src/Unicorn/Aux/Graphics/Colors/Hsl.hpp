#ifndef Unicorn_Aux_Graphics_Colors_Hsl_hpp
#define Unicorn_Aux_Graphics_Colors_Hsl_hpp

namespace Unicorn::Aux::Graphics::Colors
{
	template <typename T = float>
	struct Hsl
	{
		using channel_type = T;

		union
		{
			T HSL[3];
			struct
			{
				T H;
				T S;
				T L;
			};
		};

		constexpr T &operator[](size_t index)
		{
			return HSL[index];
		}

		constexpr const T &operator[](size_t index) const
		{
			return HSL[index];
		}
	};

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
						T H;
						T S;
						T L;
					};
				};
				T A;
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
