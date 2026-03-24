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

#ifndef Kros_XrUi_Styling_FlowSpec_hpp
#define Kros_XrUi_Styling_FlowSpec_hpp

#include <variant>

#include "Flow.hpp"
#include "Groups/FlowStyle.hpp"

namespace Kros::XrUi::Styling
{
	class FlowStyle;
	
	//! \brief The specification of directions along which content (such as text) is layed out horizontally.
	struct HorizontalFlowSpec
	{
		public:
			static const		HorizontalFlowSpec	UnspecifiedHorizontal;
			static constexpr	HorizontalFlow		LtrTtb	= HorizontalFlow::LtrTtb;
			static constexpr	HorizontalFlow		LtrBtt	= HorizontalFlow::LtrBtt;
			static constexpr	HorizontalFlow		RtlTtb	= HorizontalFlow::RtlTtb;
			
			static constexpr Orientation Orientation = Orientation::Horizontal;
			
			constexpr HorizontalFlowSpec();
			constexpr HorizontalFlowSpec(HorizontalFlow other);
			
			constexpr explicit operator HorizontalFlow() const;
			
			constexpr bool operator ==(HorizontalFlowSpec rhs) const;
			constexpr bool operator !=(HorizontalFlowSpec rhs) const;
			
			constexpr bool GetIsFullySpecified() const;
			constexpr HorizontalFlowSpec GetCascaded(HorizontalFlowSpec upper) const;
			constexpr void Cascade(HorizontalFlowSpec upper);
			constexpr HorizontalFlow Compute(std::optional<HorizontalFlow> parent) const;
		private:
			std::optional<HorizontalFlow> mFlow;
			
			constexpr HorizontalFlowSpec(std::nullopt_t value);
	};
	
	//! \brief The specification of directions along which content (such as text) is layed out vertically.
	struct VerticalFlowSpec
	{
		public:
			static const		VerticalFlowSpec	UnspecifiedVertical;
			static constexpr	VerticalFlow		TtbLtr	= VerticalFlow::TtbLtr;
			static constexpr	VerticalFlow		TtbRtl	= VerticalFlow::TtbRtl;
			
			static constexpr Orientation Orientation = Orientation::Vertical;
			
			constexpr VerticalFlowSpec();
			constexpr VerticalFlowSpec(VerticalFlow other);
			
			constexpr explicit operator VerticalFlow() const;
			
			constexpr bool operator ==(VerticalFlowSpec rhs) const;
			constexpr bool operator !=(VerticalFlowSpec rhs) const;
			
			constexpr bool GetIsFullySpecified() const;
			constexpr VerticalFlowSpec GetCascaded(VerticalFlowSpec upper) const;
			constexpr void Cascade(VerticalFlowSpec upper);
			constexpr VerticalFlow Compute(std::optional<VerticalFlow> parent) const;
		private:
			std::optional<VerticalFlow> mFlow;
			
			constexpr VerticalFlowSpec(std::nullopt_t value);
	};
	
	inline constexpr HorizontalFlowSpec::HorizontalFlowSpec() :
		HorizontalFlowSpec(std::nullopt)
	{
	}
	
	inline constexpr HorizontalFlowSpec::HorizontalFlowSpec(std::nullopt_t value) :
		mFlow(value)
	{
	}
	
	inline constexpr const HorizontalFlowSpec HorizontalFlowSpec::UnspecifiedHorizontal(std::nullopt);
	
	inline constexpr HorizontalFlowSpec::HorizontalFlowSpec(HorizontalFlow other) :
		mFlow(other)
	{
	}
	
	inline constexpr HorizontalFlowSpec::operator HorizontalFlow() const
	{
		return mFlow.value();
	}
	
	inline constexpr bool HorizontalFlowSpec::operator ==(HorizontalFlowSpec rhs) const
	{
		return mFlow == rhs.mFlow;
	}
	
	inline constexpr bool HorizontalFlowSpec::operator !=(HorizontalFlowSpec rhs) const
	{
		return mFlow != rhs.mFlow;
	}
	
	inline constexpr bool HorizontalFlowSpec::GetIsFullySpecified() const
	{
		return mFlow.has_value();
	}
	
	inline constexpr HorizontalFlow HorizontalFlowSpec::Compute(std::optional<HorizontalFlow> parent) const
	{
		if (mFlow)
			return *mFlow;
		else
			return parent.value();
	}
	
	inline constexpr VerticalFlowSpec::VerticalFlowSpec() :
		VerticalFlowSpec(std::nullopt)
	{
	}
	
	inline constexpr VerticalFlowSpec::VerticalFlowSpec(std::nullopt_t value) :
		mFlow(value)
	{
	}
	
	inline constexpr const VerticalFlowSpec VerticalFlowSpec::UnspecifiedVertical(std::nullopt);
	
	inline constexpr VerticalFlowSpec::VerticalFlowSpec(VerticalFlow other) :
		mFlow(other)
	{
	}
	
	inline constexpr VerticalFlowSpec::operator VerticalFlow() const
	{
		return mFlow.value();
	}
	
	inline constexpr bool VerticalFlowSpec::operator ==(VerticalFlowSpec rhs) const
	{
		return mFlow == rhs.mFlow;
	}
	
	inline constexpr bool VerticalFlowSpec::operator !=(VerticalFlowSpec rhs) const
	{
		return mFlow != rhs.mFlow;
	}
	
	inline constexpr bool VerticalFlowSpec::GetIsFullySpecified() const
	{
		return mFlow.has_value();
	}
	
	inline constexpr HorizontalFlowSpec HorizontalFlowSpec::GetCascaded(HorizontalFlowSpec upper) const
	{
		if (mFlow)
			return *mFlow;
		else
			return upper;
	}

	inline constexpr VerticalFlowSpec VerticalFlowSpec::GetCascaded(VerticalFlowSpec upper) const
	{
		if (mFlow)
			return *mFlow;
		else
			return upper;
	}

	inline constexpr void HorizontalFlowSpec::Cascade(HorizontalFlowSpec upper)
	{
		if (!mFlow)
			*this = upper;
	}

	inline constexpr void VerticalFlowSpec::Cascade(VerticalFlowSpec upper)
	{
		if (!mFlow)
			*this = upper;
	}
	
	inline constexpr VerticalFlow VerticalFlowSpec::Compute(std::optional<VerticalFlow> parent) const
	{
		if (mFlow)
			return *mFlow;
		else
			return parent.value();
	}
	
	//! \brief The specification of directions along which content (such as text) is layed out.
	struct FlowSpec
	{
		public:
			static const	 	FlowSpec			Unspecified;
			static constexpr	HorizontalFlowSpec	UnspecifiedHorizontal	= HorizontalFlowSpec::UnspecifiedHorizontal;
			static constexpr	HorizontalFlow		LtrTtb					= HorizontalFlow::LtrTtb;
			static constexpr	HorizontalFlow		LtrBtt					= HorizontalFlow::LtrBtt;
			static constexpr	HorizontalFlow		RtlTtb					= HorizontalFlow::RtlTtb;
			static constexpr	VerticalFlowSpec	UnspecifiedVertical		= VerticalFlowSpec::UnspecifiedVertical;
			static constexpr	VerticalFlow		TtbLtr					= VerticalFlow::TtbLtr;
			static constexpr	VerticalFlow		TtbRtl					= VerticalFlow::TtbRtl;
			
			constexpr FlowSpec(HorizontalFlowSpec other);
			constexpr FlowSpec(VerticalFlowSpec other);
			
			constexpr bool GetIsFullySpecified() const;
			
			constexpr Flow Compute(const FlowStyle &flows) const;
		private:
			std::variant
			<
				std::monostate,
				HorizontalFlowSpec,
				VerticalFlowSpec
			>
			mFlow;
			
			constexpr FlowSpec(std::monostate value);
	};
	
	inline constexpr FlowSpec::FlowSpec(std::monostate other) :
		mFlow(other)
	{
	}
	
	inline constexpr const FlowSpec FlowSpec::Unspecified = FlowSpec(std::monostate());
	
	inline constexpr FlowSpec::FlowSpec(HorizontalFlowSpec other) :
		mFlow(other)
	{
	}
	
	inline constexpr FlowSpec::FlowSpec(VerticalFlowSpec other) :
		mFlow(other)
	{
	}
	
	inline constexpr bool FlowSpec::GetIsFullySpecified() const
	{
		return
			std::holds_alternative<HorizontalFlowSpec>(mFlow) or
			std::holds_alternative<VerticalFlowSpec>(mFlow);
	}
	
	constexpr Flow FlowSpec::Compute(const FlowStyle &flows) const
	{
		if (std::holds_alternative<std::monostate>(mFlow))
			return flows.GetPreferredFlow();
		else if (const auto horizontalFlow = std::get_if<HorizontalFlowSpec>(&mFlow))
			return horizontalFlow->Compute(flows.PreferredHorizontalFlow);
		else if (const auto verticalFlow = std::get_if<VerticalFlowSpec>(&mFlow))
			return verticalFlow->Compute(flows.PreferredVerticalFlow);
		else
			throw std::bad_variant_access();
	}
}

#endif
