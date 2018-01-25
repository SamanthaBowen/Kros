#ifndef Unicorn_Aux_Colors_Cmyk_hpp
#define Unicorn_Aux_Colors_Cmyk_hpp

namespace Unicorn
{
namespace Aux
{
namespace Colors
{
	template <typename T = float>
	struct Cmyk
	{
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
}
}

#endif
