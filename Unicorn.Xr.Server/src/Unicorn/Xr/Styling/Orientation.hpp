#ifndef Unicorn_Xr_Styling_Orientation_hpp
#define Unicorn_Xr_Styling_Orientation_hpp

#include <optional>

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
			static const OrientationSpec Unspecified;
			static constexpr Orientation Horizontal	= Orientation::Horizontal;
			static constexpr Orientation Vertical	= Orientation::Vertical;
			// TODO: Where is Primary and Secondary?
			
			constexpr OrientationSpec();
			constexpr OrientationSpec(Orientation orientation);
			
			constexpr explicit operator Orientation() const;
			
			constexpr bool operator ==(const OrientationSpec &rhs) const;
			constexpr bool operator !=(const OrientationSpec &rhs) const;
			
			constexpr bool GetIsFullySpecified() const;
			constexpr OrientationSpec Cascade(OrientationSpec upper) const;
			constexpr Orientation Compute(std::optional<Orientation> parent) const;
		private:
			enum class Value :
				int8_t
			{
				Unspecified	= -1,
				Horizontal	= (int8_t)Orientation::Horizontal,
				Vertical	= (int8_t)Orientation::Vertical,
			};
			
			Value mValue;
			
			constexpr OrientationSpec(Value value);
	};
	
	inline constexpr OrientationSpec::OrientationSpec() :
		OrientationSpec(Value::Unspecified)
	{
	}
	
	inline constexpr OrientationSpec::OrientationSpec(Value value) :
		mValue(value)
	{
	}
	
	inline constexpr const OrientationSpec OrientationSpec::Unspecified;
	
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
		return *this != Unspecified;
	}
	
	inline constexpr OrientationSpec OrientationSpec::Cascade(OrientationSpec upper) const
	{
		switch (mValue)
		{
			case Value::Unspecified:
				return upper;
			default:
				return *this;
		}
	}
	
	inline constexpr Orientation OrientationSpec::Compute(std::optional<Orientation> parent) const
	{
		switch (mValue)
		{
			case Value::Unspecified:
				return parent.value();
			case Value::Horizontal:
				return Orientation::Horizontal;
			case Value::Vertical:
				return Orientation::Vertical;
		}
	}
}

#endif
