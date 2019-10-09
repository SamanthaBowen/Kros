#ifndef Unicorn_Xr_Styling_LinearDirection_hpp
#define Unicorn_Xr_Styling_LinearDirection_hpp

namespace Unicorn::Xr::Styling
{
	//! \brief The direction that content is placed.
	enum class LinearDirection :
		int8_t
	{
		Backward	= -1,	//! \brief The X/Y/Z position increases as logical position increases.
		Forward		=  1,	//! \brief The X/Y/Z position decreases as logical position increases.
	};
	
	class LinearDirectionSpec
	{
		public:
			static const LinearDirectionSpec Auto;
			static constexpr LinearDirection Backward	= LinearDirection::Backward;
			static constexpr LinearDirection Forward	= LinearDirection::Forward;
			
			constexpr LinearDirectionSpec(LinearDirection linearDirection);
			
			constexpr explicit operator LinearDirection() const;
		private:
			enum class Value :
				int8_t
			{
				Auto		= 0,
				Backward	= (int8_t)LinearDirection::Backward,
				Forward		= (int8_t)LinearDirection::Forward,
			};
			
			constexpr LinearDirectionSpec(Value value);
			
			Value mValue;
	};
	
	inline constexpr LinearDirectionSpec::LinearDirectionSpec(Value value) :
		mValue(value)
	{
	}
	
	inline constexpr const LinearDirectionSpec LinearDirectionSpec::Auto =
		LinearDirectionSpec(LinearDirectionSpec::Value::Auto);
	
	inline constexpr LinearDirectionSpec::LinearDirectionSpec(LinearDirection linearDirection) :
		mValue(Value(linearDirection))
	{
	}
	
	inline constexpr LinearDirectionSpec::operator LinearDirection() const
	{
		return LinearDirection(mValue);
	}
}

#endif
