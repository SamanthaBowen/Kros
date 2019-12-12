#ifndef Xr_FrameEndInfo_hpp
#define Xr_FrameEndInfo_hpp

#include <openxr/openxr.h>

#include "Time.hpp"

namespace Xr
{
	class FrameEndInfo
	{
		public:
			constexpr FrameEndInfo(Time displayTime, EnvironmentBlendMode environmentBlendMode);
			
			constexpr operator const XrFrameEndInfo &() const;
			
			constexpr const void *GetNext() const;
			constexpr void SetNext(const void *next);
			
			constexpr Time GetDisplayTime() const;
			constexpr void SetDisplayTime(Time displayTime);
			
			constexpr EnvironmentBlendMode GetEnvironmentBlendMode() const;
			constexpr void SetEnvironmentBlendMode(EnvironmentBlendMode environmentBlendMode);
			
			// TODO: Layers
		private:
			XrFrameEndInfo mInternal;
	};
	
	inline constexpr FrameEndInfo::FrameEndInfo(Time displayTime, EnvironmentBlendMode environmentBlendMode) :
		mInternal({ XR_TYPE_FRAME_END_INFO })
	{
		SetNext(nullptr);
		SetDisplayTime(displayTime);
		SetEnvironmentBlendMode(environmentBlendMode);
		mInternal.layerCount = 0;
		mInternal.layers = nullptr;
	}
	
	inline constexpr FrameEndInfo::operator const XrFrameEndInfo &() const
	{
		return mInternal;
	}
	
	inline constexpr const void *FrameEndInfo::GetNext() const
	{
		return mInternal.next;
	}
	
	inline constexpr void FrameEndInfo::SetNext(const void *next)
	{
		mInternal.next = next;
	}
	
	inline constexpr Time FrameEndInfo::GetDisplayTime() const
	{
		return mInternal.displayTime;
	}
	
	inline constexpr void FrameEndInfo::SetDisplayTime(Time displayTime)
	{
		mInternal.displayTime = displayTime;
	}
	
	inline constexpr EnvironmentBlendMode FrameEndInfo::GetEnvironmentBlendMode() const
	{
		return mInternal.environmentBlendMode;
	}
	
	inline constexpr void FrameEndInfo::SetEnvironmentBlendMode(EnvironmentBlendMode environmentBlendMode)
	{
		mInternal.environmentBlendMode = environmentBlendMode;
	}
}

#endif
