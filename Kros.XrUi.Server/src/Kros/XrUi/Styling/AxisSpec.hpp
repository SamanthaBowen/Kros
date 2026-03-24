/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#ifndef Kros_XrUi_Styling_AxisSpec_hpp
#define Kros_XrUi_Styling_AxisSpec_hpp

#include <variant>

#include "Flow.hpp"
#include "LogicalAxis.hpp"

namespace Kros::XrUi::Styling
{
	//! \brief Represents a specification of an axis.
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
		mValue
		(
			(other == LogicalAxis::Tertiary) ?
				decltype(mValue)(Axis::Z) :
				decltype(mValue)(other)
		)
	{
	}
	
	// TODO: Use Orientation as argument instead of Flow.
	inline constexpr Axis AxisSpec::Compute(const Flow &flow) const
	{
		if (std::holds_alternative<std::monostate>(mValue))
			return Primary.Compute(flow.Orientation);
		else if (const auto axis = std::get_if<Axis>(&mValue))
			return *axis;
		else if (const auto logicalAxis = std::get_if<LogicalAxis>(&mValue))
			return logicalAxis->Compute(flow.Orientation);
		else
			throw std::bad_variant_access();
	}
}

#endif
