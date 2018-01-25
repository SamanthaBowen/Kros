#ifndef Unicorn_Aux_Colors_Rgb_hpp
#define Unicorn_Aux_Colors_Rgb_hpp

namespace Unicorn
{
namespace Aux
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

#endif
