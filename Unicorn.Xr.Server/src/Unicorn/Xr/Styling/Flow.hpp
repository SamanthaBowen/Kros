#ifndef Unicorn_Xr_Styling_Flow_hpp
#define Unicorn_Xr_Styling_Flow_hpp

#include "Axis.hpp"
#include "LinearDirection.hpp"
#include "Orientation.hpp"

namespace Unicorn::Xr::Styling
{
	struct HorizontalFlow
	{
		static const HorizontalFlow LtrTtb;
		static const HorizontalFlow LtrBtt;
		static const HorizontalFlow RtlTtb;
		
		static constexpr Orientation Orientation = Orientation::Horizontal;
		
		LinearDirection PrimaryLinearDirection;
		LinearDirection SecondaryLinearDirection;
		
		constexpr HorizontalFlow(LinearDirection primaryLinearDirection, LinearDirection secondaryLinearDirection);
	};
	
	struct VerticalFlow
	{
		static const VerticalFlow TtbLtf;
		static const VerticalFlow TtbRtl;
		
		static constexpr Orientation Orientation = Orientation::Vertical;
		
		LinearDirection PrimaryLinearDirection;
		LinearDirection SecondaryLinearDirection;
		
		constexpr VerticalFlow(LinearDirection primaryLinearDirection, LinearDirection secondaryLinearDirection);
	};
	
	inline constexpr HorizontalFlow::HorizontalFlow(LinearDirection primaryLinearDirection, LinearDirection secondaryLinearDirection) :
		PrimaryLinearDirection(primaryLinearDirection),
		SecondaryLinearDirection(secondaryLinearDirection)
	{
	}
	
	inline constexpr VerticalFlow::VerticalFlow(LinearDirection primaryLinearDirection, LinearDirection secondaryLinearDirection) :
		PrimaryLinearDirection(primaryLinearDirection),
		SecondaryLinearDirection(secondaryLinearDirection)
	{
	}
	
	inline constexpr const HorizontalFlow HorizontalFlow::LtrTtb(LinearDirection::Forward, LinearDirection::Backward);
	inline constexpr const HorizontalFlow HorizontalFlow::LtrBtt(LinearDirection::Forward, LinearDirection::Forward);
	inline constexpr const HorizontalFlow HorizontalFlow::RtlTtb(LinearDirection::Backward, LinearDirection::Backward);
	
	inline constexpr const VerticalFlow VerticalFlow::TtbLtf(LinearDirection::Backward, LinearDirection::Forward);
	inline constexpr const VerticalFlow VerticalFlow::TtbRtl(LinearDirection::Backward, LinearDirection::Backward);
	
	struct Flow
	{
		static constexpr HorizontalFlow LtrTtb	= HorizontalFlow::LtrTtb;
		static constexpr HorizontalFlow LtrBtt	= HorizontalFlow::LtrBtt;
		static constexpr HorizontalFlow RtlTtb	= HorizontalFlow::RtlTtb;
		static constexpr VerticalFlow TtbLtf	= VerticalFlow::TtbLtf;
		static constexpr VerticalFlow TtbRtl	= VerticalFlow::TtbRtl;
		
		Orientation Orientation;
		LinearDirection PrimaryLinearDirection;
		LinearDirection SecondaryLinearDirection;
		
		constexpr Flow(enum Orientation orientation, LinearDirection primaryLinearDirection, LinearDirection secondaryLinearDirection);
		
		constexpr Flow(HorizontalFlow other);
		constexpr Flow(VerticalFlow other);
		
		constexpr Axis GetPrimaryAxis() const;
		constexpr Axis GetSecondaryAxis() const;
	};
	
	inline constexpr Flow::Flow(HorizontalFlow other) :
		Flow(Orientation::Horizontal, other.PrimaryLinearDirection, other.SecondaryLinearDirection)
	{
	}
	
	inline constexpr Flow::Flow(VerticalFlow other) :
		Flow(Orientation::Vertical, other.PrimaryLinearDirection, other.SecondaryLinearDirection)
	{
	}
	
	inline constexpr Flow::Flow(enum Orientation orientation, LinearDirection primaryLinearDirection, LinearDirection secondaryLinearDirection) :
		Orientation(orientation),
		PrimaryLinearDirection(primaryLinearDirection),
		SecondaryLinearDirection(secondaryLinearDirection)
	{
	}
	
	inline constexpr Axis Flow::GetPrimaryAxis() const
	{
		switch (Orientation)
		{
			case Orientation::Horizontal:
				return Axis::X;
			case Orientation::Vertical:
				return Axis::Y;
		}
	}
	
	inline constexpr Axis Flow::GetSecondaryAxis() const
	{
		switch (Orientation)
		{
			case Orientation::Horizontal:
				return Axis::Y;
			case Orientation::Vertical:
				return Axis::X;
		}
	}
}

#endif
