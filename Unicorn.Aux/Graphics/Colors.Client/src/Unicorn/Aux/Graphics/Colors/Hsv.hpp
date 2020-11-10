#ifndef Unicorn_Aux_Graphics_Colors_Hsv_hpp
#define Unicorn_Aux_Graphics_Colors_Hsv_hpp

namespace Unicorn::Aux::Graphics::Colors
{
	/*!
		\brief Represents a color space dependent color encoded as Hue, Saturation, and Value.

		For unsigned integer types, channel values range from the minimum value (0) to the maximum value.
		For floating-point types, channel values fit the range [0, 1].

		\tparam T The color channel scalar type.
	*/
	template <typename T = float>
	struct Hsv
	{
		using channel_type = T;

		union
		{
			T HSV[3];
			struct
			{
				T H;	//!< Hue
				T S;	//!< Saturation
				T V;	//!< Value
			};
		};

		/*!
			\brief Access channel value.

			[0] = Hue
			[1] = Saturation
			[2] = Value
		*/
		constexpr T &operator[](size_t index)
		{
			return HSV[index];
		}

		/*!
			\brief Access channel value.

			[0] = Hue
			[1] = Saturation
			[2] = Value
		*/
		constexpr const T &operator[](size_t index) const
		{
			return HSV[index];
		}
	};

	/*!
		\brief Similar to Hsv, but with an Opacity (Alpha) channel.
	*/
	template <typename T = float>
	struct Hsva
	{
		using channel_type = T;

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
						T H;	//!< Hue
						T S;	//!< Saturation
						T V;	//!< Value
					};
				};
				T A;	//!< Alpha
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

#endif
