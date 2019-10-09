#ifndef Unicorn_Xr_Styling_FlowSpec_hpp
#define Unicorn_Xr_Styling_FlowSpec_hpp

#include "Flow.hpp"

namespace Unicorn::Xr::Styling
{
	struct HorizontalFlowSpec
	{
		public:
			static const		HorizontalFlowSpec AutoHorizontal;
			static constexpr	HorizontalFlow LtrTtb	= HorizontalFlow::LtrTtb;
			static constexpr	HorizontalFlow LtrBtt	= HorizontalFlow::LtrBtt;
			static constexpr	HorizontalFlow RtlTtb	= HorizontalFlow::RtlTtb;
			
			static constexpr Orientation Orientation = Orientation::Horizontal;
			
			constexpr HorizontalFlowSpec(HorizontalFlow other);
			
			constexpr bool GetIsFullySpecified() const;
		private:
			std::optional<HorizontalFlow> mFlow;
			
			constexpr HorizontalFlowSpec(std::nullopt_t value);
	};
	
	struct VerticalFlowSpec
	{
		public:
			static const		VerticalFlowSpec AutoVertical;
			static constexpr	VerticalFlow TtbLtf	= VerticalFlow::TtbLtf;
			static constexpr	VerticalFlow TtbRtl	= VerticalFlow::TtbRtl;
			
			static constexpr Orientation Orientation = Orientation::Vertical;
			
			constexpr VerticalFlowSpec(VerticalFlow other);
			
			constexpr bool GetIsFullySpecified() const;
		private:
			std::optional<VerticalFlow> mFlow;
			
			constexpr VerticalFlowSpec(std::nullopt_t value);
	};
	
	inline constexpr HorizontalFlowSpec::HorizontalFlowSpec(std::nullopt_t value) :
		mFlow(value)
	{
	}
	
	inline constexpr const HorizontalFlowSpec HorizontalFlowSpec::AutoHorizontal(std::nullopt);
	
	inline constexpr HorizontalFlowSpec::HorizontalFlowSpec(HorizontalFlow other) :
		mFlow(other)
	{
	}
	
	inline constexpr bool HorizontalFlowSpec::GetIsFullySpecified() const
	{
		return mFlow.has_value();
	}
	
	inline constexpr VerticalFlowSpec::VerticalFlowSpec(std::nullopt_t value) :
		mFlow(value)
	{
	}
	
	inline constexpr const VerticalFlowSpec VerticalFlowSpec::AutoVertical(std::nullopt);
	
	inline constexpr VerticalFlowSpec::VerticalFlowSpec(VerticalFlow other) :
		mFlow(other)
	{
	}
	
	inline constexpr bool VerticalFlowSpec::GetIsFullySpecified() const
	{
		return mFlow.has_value();
	}
	
	struct FlowSpec
	{
		public:
			static const	 	FlowSpec			Auto;
			static constexpr	HorizontalFlowSpec	AutoHorizontal	= HorizontalFlowSpec::AutoHorizontal;
			static constexpr	HorizontalFlow		LtrTtb			= HorizontalFlow::LtrTtb;
			static constexpr	HorizontalFlow		LtrBtt			= HorizontalFlow::LtrBtt;
			static constexpr	HorizontalFlow		RtlTtb			= HorizontalFlow::RtlTtb;
			static constexpr	VerticalFlowSpec	AutoVertical	= VerticalFlowSpec::AutoVertical;
			static constexpr	VerticalFlow		TtbLtf			= VerticalFlow::TtbLtf;
			static constexpr	VerticalFlow		TtbRtl			= VerticalFlow::TtbRtl;
			
			constexpr FlowSpec(HorizontalFlowSpec other);
			constexpr FlowSpec(VerticalFlowSpec other);
			
			constexpr bool GetIsFullySpecified() const;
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
	
	inline constexpr const FlowSpec FlowSpec::Auto = FlowSpec(std::monostate());
	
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
}

#endif
