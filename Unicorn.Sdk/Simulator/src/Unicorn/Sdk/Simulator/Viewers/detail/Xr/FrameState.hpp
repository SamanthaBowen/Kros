#ifndef Xr_FrameState_hpp
#define Xr_FrameState_hpp

#include <openxr/openxr.h>

#include "Time.hpp"
#include "Duration.hpp"

namespace Xr
{
	class FrameState
	{
		public:
			constexpr FrameState();
			
			constexpr operator XrFrameState &();
			constexpr operator const XrFrameState &() const;
			
			constexpr void *GetNext() const;
			constexpr void SetNext(void *next);
			
			constexpr Time GetPredictedDisplayTime() const;
			constexpr void SetPredictedDisplayTime(Time predictedDisplayTime);
			
			constexpr Duration GetPredictedDisplayPeriod() const;
			constexpr void SetPredictedDisplayPeriod(Duration predictedDisplayPeriod);
			
			constexpr bool GetShouldRender() const;
			constexpr void SetShouldRender(bool shouldRender);
		private:
			XrFrameState mInternal;
	};
	
	inline constexpr FrameState::FrameState() :
		mInternal({ XR_TYPE_FRAME_STATE })
	{
		SetNext(nullptr);
	}
	
	inline constexpr FrameState::operator XrFrameState &()
	{
		return mInternal;
	}
	
	inline constexpr FrameState::operator const XrFrameState &() const
	{
		return mInternal;
	}
	
	inline constexpr void *FrameState::GetNext() const
	{
		return mInternal.next;
	}
	
	inline constexpr void FrameState::SetNext(void *next)
	{
		mInternal.next = next;
	}
	
	inline constexpr Time FrameState::GetPredictedDisplayTime() const
	{
		return mInternal.predictedDisplayTime;
	}
	
	inline constexpr void FrameState::SetPredictedDisplayTime(Time predictedDisplayTime)
	{
		mInternal.predictedDisplayTime = predictedDisplayTime;
	}
	
	inline constexpr Duration FrameState::GetPredictedDisplayPeriod() const
	{
		return mInternal.predictedDisplayPeriod;
	}
	
	inline constexpr void FrameState::SetPredictedDisplayPeriod(Duration predictedDisplayPeriod)
	{
		mInternal.predictedDisplayPeriod = predictedDisplayPeriod;
	}
	
	inline constexpr bool FrameState::GetShouldRender() const
	{
		return mInternal.shouldRender;
	}
	
	inline constexpr void FrameState::SetShouldRender(bool shouldRender)
	{
		mInternal.shouldRender = shouldRender ? XR_TRUE : XR_FALSE;
	}
}

#endif
