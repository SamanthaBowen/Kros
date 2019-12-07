#ifndef Xr_SessionBeginInfo_hpp
#define Xr_SessionBeginInfo_hpp

#include <openxr/openxr.h>

#include "ViewConfigurationType.hpp"

namespace Xr
{
	class SessionBeginInfo
	{
		public:
			SessionBeginInfo();
			explicit SessionBeginInfo(ViewConfigurationType primaryViewConfigurationType);
			
			constexpr operator const XrSessionBeginInfo &() const;
			
			constexpr const void *GetNext() const;
			constexpr void SetNext(const void *next);
			
			ViewConfigurationType GetPrimaryViewConfigurationType() const;
			void SetPrimaryViewConfigurationType(ViewConfigurationType viewConfigurationType);
		private:
			XrSessionBeginInfo mInternal;
	};
	
	inline SessionBeginInfo::SessionBeginInfo() :
		mInternal({ XR_TYPE_SESSION_BEGIN_INFO })
	{
		SetNext(nullptr);
	}
	
	inline SessionBeginInfo::SessionBeginInfo(ViewConfigurationType primaryViewConfigurationType) :
		mInternal({ XR_TYPE_SESSION_BEGIN_INFO })
	{
		SetNext(nullptr);
		SetPrimaryViewConfigurationType(primaryViewConfigurationType);
	}
	
	inline constexpr SessionBeginInfo::operator const XrSessionBeginInfo &() const
	{
		return mInternal;
	}
	
	inline constexpr const void *SessionBeginInfo::GetNext() const
	{
		return mInternal.next;
	}
	
	inline constexpr void SessionBeginInfo::SetNext(const void *next)
	{
		mInternal.next = next;
	}
	
	inline ViewConfigurationType SessionBeginInfo::GetPrimaryViewConfigurationType() const
	{
		return mInternal.primaryViewConfigurationType;
	}
	
	inline void SessionBeginInfo::SetPrimaryViewConfigurationType(ViewConfigurationType primaryViewConfigurationType)
	{
		mInternal.primaryViewConfigurationType = primaryViewConfigurationType;
	}
}

#endif
