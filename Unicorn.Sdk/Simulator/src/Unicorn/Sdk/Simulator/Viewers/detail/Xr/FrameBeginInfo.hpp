#ifndef Xr_FrameBeginInfo_hpp
#define Xr_FrameBeginInfo_hpp

#include <openxr/openxr.h>

namespace Xr
{
	class FrameBeginInfo
	{
		public:
			constexpr FrameBeginInfo();
			
			constexpr operator const XrFrameBeginInfo &() const;
			
			constexpr const void *GetNext() const;
			constexpr void SetNext(const void *next);
		private:
			XrFrameBeginInfo mInternal;
	};
	
	inline constexpr FrameBeginInfo::FrameBeginInfo() :
		mInternal({ XR_TYPE_FRAME_BEGIN_INFO })
	{
		SetNext(nullptr);
	}
	
	inline constexpr FrameBeginInfo::operator const XrFrameBeginInfo &() const
	{
		return mInternal;
	}
	
	inline constexpr const void *FrameBeginInfo::GetNext() const
	{
		return mInternal.next;
	}
	
	inline constexpr void FrameBeginInfo::SetNext(const void *next)
	{
		mInternal.next = next;
	}
}

#endif
