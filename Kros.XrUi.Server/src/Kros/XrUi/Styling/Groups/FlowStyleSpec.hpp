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

#ifndef Kros_XrUi_Styling_Groups_FlowStyleSpec_hpp
#define Kros_XrUi_Styling_Groups_FlowStyleSpec_hpp

#include "../FlowSpec.hpp"
#include "FlowStyle.hpp"

namespace Kros::XrUi::Styling
{
	struct FlowStyleSpec
	{
		OrientationSpec PreferredOrientation;
		HorizontalFlowSpec PreferredHorizontalFlow;
		VerticalFlowSpec PreferredVerticalFlow;
		
		constexpr explicit operator FlowStyle() const;
		
		/* TODO: 
		bool operator ==(const FlowStyleSpec &rhs) const;
		bool operator !=(const FlowStyleSpec &rhs) const;
		*/
		
		bool GetIsDefault() const;
		bool GetIsFullySpecified() const;
		FlowStyleSpec GetCascaded(const FlowStyleSpec &upper) const;
		void Cascade(const FlowStyleSpec &upper);
		FlowStyle Compute(std::optional<std::reference_wrapper<const FlowStyle>> parent) const;
	};

	inline constexpr FlowStyleSpec::operator FlowStyle() const
	{
		return
			FlowStyle
			{
				Orientation(PreferredOrientation),
				HorizontalFlow(PreferredHorizontalFlow),
				VerticalFlow(PreferredVerticalFlow)
			};
	}

	/* TODO: 
	inline bool FlowStyleSpec::operator ==(const FlowStyleSpec &rhs) const
	{
		return
			(PreferredOrientation == rhs.PreferredOrientation) and
			(PreferredHorizontalFlow == rhs.PreferredHorizontalFlow) and
			(PreferredVerticalFlow == rhs.PreferredVerticalFlow);
	}
	
	inline bool FlowStyleSpec::operator !=(const FlowStyleSpec &rhs) const
	{
		return
			(PreferredOrientation != rhs.PreferredOrientation) or
			(PreferredHorizontalFlow != rhs.PreferredHorizontalFlow) or
			(PreferredVerticalFlow != rhs.PreferredVerticalFlow);
	}
	*/
	
	inline bool FlowStyleSpec::GetIsDefault() const
	{
		return
			(PreferredOrientation == OrientationSpec::Unspecified) and
			(PreferredHorizontalFlow == HorizontalFlowSpec::UnspecifiedHorizontal) and
			(PreferredVerticalFlow == VerticalFlowSpec::UnspecifiedVertical);
	}
	
	inline bool FlowStyleSpec::GetIsFullySpecified() const
	{
		return
			PreferredOrientation.GetIsFullySpecified() and
			PreferredHorizontalFlow.GetIsFullySpecified() and
			PreferredVerticalFlow.GetIsFullySpecified();
	}
	
	inline FlowStyleSpec FlowStyleSpec::GetCascaded(const FlowStyleSpec &upper) const
	{
		return
			FlowStyleSpec
			{
				PreferredOrientation.GetCascaded(upper.PreferredOrientation),
				PreferredHorizontalFlow.GetCascaded(upper.PreferredHorizontalFlow),
				PreferredVerticalFlow.GetCascaded(upper.PreferredVerticalFlow)
			};
	}

	inline void FlowStyleSpec::Cascade(const FlowStyleSpec &upper)
	{
		PreferredOrientation.Cascade(upper.PreferredOrientation);
		PreferredHorizontalFlow.Cascade(upper.PreferredHorizontalFlow);
		PreferredVerticalFlow.Cascade(upper.PreferredVerticalFlow);
	}
	
	inline FlowStyle FlowStyleSpec::Compute(std::optional<std::reference_wrapper<const FlowStyle>> parent) const
	{
		return
			FlowStyle
			{
				PreferredOrientation.Compute(parent ? parent->get().PreferredOrientation : std::optional<Orientation>(std::nullopt)),
				PreferredHorizontalFlow.Compute(parent ? parent->get().PreferredHorizontalFlow : std::optional<HorizontalFlow>(std::nullopt)),
				PreferredVerticalFlow.Compute(parent ? parent->get().PreferredVerticalFlow : std::optional<VerticalFlow>(std::nullopt))
			};
	}
}

#endif
