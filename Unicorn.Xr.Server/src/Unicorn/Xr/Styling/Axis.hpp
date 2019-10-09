#ifndef Unicorn_Xr_Styling_Axis_hpp
#define Unicorn_Xr_Styling_Axis_hpp

namespace Unicorn::Xr::Styling
{
	namespace detail
	{
		enum class AxisValue :
			uint8_t
		{
			X	= 0,
			Y	= 1,
			Z	= 2,
		};
		
		template <typename T>
		auto A(AxisValue axis, T &&obj)
		{
			switch (axis)
			{
				case AxisValue::X:
					return X(std::forward<T>(obj));
				case AxisValue::Y:
					return Y(std::forward<T>(obj));
				case AxisValue::Z:
					return Z(std::forward<T>(obj));
			}
		}
	}
	
	class Axis
	{
		public:
			static const Axis X;
			static const Axis Y;
			static const Axis Z;
			
			template <typename T>
			auto operator ()(T &&obj)
			{
				return detail::A(mValue, std::forward<T>(obj));
			}
			
			constexpr explicit operator uint8_t() const;
		private:
			detail::AxisValue mValue;
			
			constexpr Axis(detail::AxisValue value);
	};
	
	inline constexpr Axis::Axis(detail::AxisValue value) :
		mValue(value)
	{
	}
	
	inline constexpr const Axis Axis::X(detail::AxisValue::X);
	inline constexpr const Axis Axis::Y(detail::AxisValue::Y);
	inline constexpr const Axis Axis::Z(detail::AxisValue::Z);
	
	inline constexpr Axis::operator uint8_t() const
	{
		return uint8_t(mValue);
	}
}

#endif
