#ifndef Xr_ViewLocateInfo_hpp
#define Xr_ViewLocateInfo_hpp

#include <openxr/openxr.h>

#include "ViewConfigurationType.hpp"
#include "Time.hpp"

namespace Xr
{
	class ViewLocateInfo
	{
		public:
			constexpr ViewLocateInfo();
			constexpr ViewLocateInfo(ViewConfigurationType viewConfigurationType, Time displayTime, XrSpace space);
			
			constexpr operator XrViewLocateInfo &();
			constexpr operator const XrViewLocateInfo &() const;
			
			constexpr const void *GetNext() const;
			constexpr void SetNext(const void *next);
			
			constexpr ViewConfigurationType GetViewConfigurationType() const;
			constexpr void SetViewConfigurationType(ViewConfigurationType viewConfigurationType);
			
			constexpr Time GetDisplayTime() const;
			constexpr void SetDisplayTime(Time time);
			
			constexpr XrSpace GetSpace() const;
			constexpr void SetSpace(XrSpace space);
		private:
			XrViewLocateInfo mInternal;
	};
	
	inline constexpr ViewLocateInfo::ViewLocateInfo() :
		mInternal({ XR_TYPE_VIEW_LOCATE_INFO })
	{
	}
	
	inline constexpr ViewLocateInfo::ViewLocateInfo(ViewConfigurationType viewConfigurationType, Time displayTime, XrSpace space) :
		ViewLocateInfo()
	{
		SetViewConfigurationType(viewConfigurationType);
		SetDisplayTime(displayTime);
		SetSpace(space);
	}
	
	inline constexpr ViewLocateInfo::operator XrViewLocateInfo &()
	{
		return mInternal;
	}
	
	inline constexpr ViewLocateInfo::operator const XrViewLocateInfo &() const
	{
		return mInternal;
	}
	
	inline constexpr const void *ViewLocateInfo::GetNext() const
	{
		return mInternal.next;
	}
	
	inline constexpr void ViewLocateInfo::SetNext(const void *next)
	{
		mInternal.next = next;
	}
	
	inline constexpr ViewConfigurationType ViewLocateInfo::GetViewConfigurationType() const
	{
		return mInternal.viewConfigurationType;
	}
	
	inline constexpr void ViewLocateInfo::SetViewConfigurationType(ViewConfigurationType viewConfigurationType)
	{
		mInternal.viewConfigurationType = viewConfigurationType;
	}
	
	inline constexpr Time ViewLocateInfo::GetDisplayTime() const
	{
		return mInternal.displayTime;
	}
	
	inline constexpr void ViewLocateInfo::SetDisplayTime(Time time)
	{
		mInternal.displayTime = time;
	}
	
	inline constexpr XrSpace ViewLocateInfo::GetSpace() const
	{
		return mInternal.space;
	}
	
	inline constexpr void ViewLocateInfo::SetSpace(XrSpace space)
	{
		mInternal.space = space;
	}
}

#endif
