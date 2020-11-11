#ifndef Unicorn_Xr_Styling_AxisSpec_hpp
#define Unicorn_Xr_Styling_AxisSpec_hpp

#include <variant>

#include "Flow.hpp"

namespace Unicorn::Xr::Styling
{
	enum class LogicalAxis :
		uint8_t
	{
		Primary,	//!< The axis along which content is first placed (left to right for English text).
		Secondary,	//!< The axis along which content arrays are placed (top to bottom for English text).
		// TODO: Tertiary, ?
	};
	
	/*!
		\return Represents a specification of an axis.
	*/
	class AxisSpec
	{
		public:
			static const AxisSpec Unspecified;
			
			static constexpr const Axis X					= Axis::X;
			static constexpr const Axis Y					= Axis::Y;
			static constexpr const Axis Z					= Axis::Z;
			static constexpr const LogicalAxis Primary		= LogicalAxis::Primary;
			static constexpr const LogicalAxis Secondary	= LogicalAxis::Secondary;
			
			constexpr AxisSpec();
			constexpr AxisSpec(Axis other);
			constexpr AxisSpec(LogicalAxis other);
			
			constexpr Axis Compute(const Flow &flow) const;
		private:
			std::variant
			<
				std::monostate,
				Axis,
				LogicalAxis
			>
			mValue;
	};
	
	inline constexpr AxisSpec::AxisSpec() :
		mValue()
	{
	}
	
	constexpr const AxisSpec AxisSpec::Unspecified;
	
	inline constexpr AxisSpec::AxisSpec(Axis other) :
		mValue(other)
	{
	}
	
	inline constexpr AxisSpec::AxisSpec(LogicalAxis other) :
		mValue(other)
	{
	}
	
	inline constexpr Axis AxisSpec::Compute(const Flow &flow) const
	{
		if (std::holds_alternative<std::monostate>(mValue))
			return AxisSpec(Primary).Compute(flow); // TODO: Allow LogicalAxis.Compute.
		else if (const auto axis = std::get_if<Axis>(&mValue))
			return *axis;
		else if (const auto logicalAxis = std::get_if<LogicalAxis>(&mValue))
		{
			switch (*logicalAxis)
			{
				case LogicalAxis::Primary:
					return flow.GetPrimaryAxis();
				case LogicalAxis::Secondary:
					return flow.GetSecondaryAxis();
			}
		}
		else
			throw std::bad_variant_access();
	}
}

#endif
