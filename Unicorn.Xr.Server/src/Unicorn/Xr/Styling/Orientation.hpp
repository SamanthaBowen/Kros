#ifndef Unicorn_Xr_Styling_Orientation_hpp
#define Unicorn_Xr_Styling_Orientation_hpp

namespace Unicorn::Xr::Styling
{
	//! \brief The orientation along which content flow occurs.
	enum class Orientation :
		int8_t
	{
		Horizontal	= 0,	//!< Content (such as text), is horizontal.
		Vertical	= 1,	//!< Content (such as text), is vertical.
	};
	
	class OrientationSpec
	{
		public:
			static const OrientationSpec Auto;
			static constexpr Orientation Horizontal	= Orientation::Horizontal;
			static constexpr Orientation Vertical	= Orientation::Vertical;
			
			constexpr OrientationSpec(Orientation orientation);
			
			constexpr explicit operator Orientation() const;
			
			constexpr bool operator ==(const OrientationSpec &rhs) const;
			constexpr bool operator !=(const OrientationSpec &rhs) const;
			
			constexpr bool GetIsFullySpecified() const;
		private:
			enum class Value :
				int8_t
			{
				Auto		= -1,
				Horizontal	= (int8_t)Orientation::Horizontal,
				Vertical	= (int8_t)Orientation::Vertical,
			};
			
			constexpr OrientationSpec(Value value);
			
			Value mValue;
	};
	
	inline constexpr OrientationSpec::OrientationSpec(Value value) :
		mValue(value)
	{
	}
	
	inline constexpr const OrientationSpec OrientationSpec::Auto = OrientationSpec(OrientationSpec::Value::Auto);
	
	inline constexpr OrientationSpec::OrientationSpec(Orientation orientation) :
		mValue(Value(orientation))
	{
	}
	
	inline constexpr OrientationSpec::operator Orientation() const
	{
		return Orientation(mValue);
	}
	
	inline constexpr bool OrientationSpec::operator ==(const OrientationSpec &rhs) const
	{
		return mValue == rhs.mValue;
	}
	
	inline constexpr bool OrientationSpec::operator !=(const OrientationSpec &rhs) const
	{
		return mValue != rhs.mValue;
	}
	
	inline constexpr bool OrientationSpec::GetIsFullySpecified() const
	{
		return *this != Auto;
	}
}

#endif
