#ifndef Xr_FrameWaitInfo_hpp
#define Xr_FrameWaitInfo_hpp

#include <openxr/openxr.h>

namespace Xr
{
	class FrameWaitInfo
	{
		public:
			constexpr FrameWaitInfo();
			
			constexpr operator const XrFrameWaitInfo &() const;
			
			constexpr const void *GetNext() const;
			constexpr void SetNext(const void *next);
		private:
			XrFrameWaitInfo mInternal;
	};
	
	inline constexpr FrameWaitInfo::FrameWaitInfo() :
		mInternal({ XR_TYPE_FRAME_WAIT_INFO })
	{
		SetNext(nullptr);
	}
	
	inline constexpr FrameWaitInfo::operator const XrFrameWaitInfo &() const
	{
		return mInternal;
	}
	
	inline constexpr const void *FrameWaitInfo::GetNext() const
	{
		return mInternal.next;
	}
	
	inline constexpr void FrameWaitInfo::SetNext(const void *next)
	{
		mInternal.next = next;
	}
}

#endif
