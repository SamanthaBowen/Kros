#ifndef Unicorn_Aux_Graphics_Colors_Hsv_hpp
#define Unicorn_Aux_Graphics_Colors_Hsv_hpp

namespace Unicorn
{
namespace Aux
{
namespace Graphics
{
namespace Colors
{
	template <typename T = float>
	struct Hsv
	{
		union
		{
			T HSV[3];
			struct
			{
				T H;
				T S;
				T V;
			};
		};

		constexpr T &operator[](size_t index)
		{
			return HSV[index];
		}

		constexpr const T &operator[](size_t index) const
		{
			return HSV[index];
		}
	};

	template <typename T = float>
	struct Hsva
	{
		union
		{
			T HSVA[4];
			struct
			{
				union
				{
					Hsv<T> HSV;
					struct
					{
						T H;
						T S;
						T V;
					};
				};
				T A;
			};
		};

		constexpr T &operator[](size_t index)
		{
			return HSVA[index];
		}

		constexpr const T &operator[](size_t index) const
		{
			return HSVA[index];
		}
	};
}
}
}
}

#endif
