#ifndef Xr_SessionCreateInfo_hpp
#define Xr_SessionCreateInfo_hpp

#include <openxr/openxr.h>

#include "System.hpp"

namespace Xr
{
	class SessionCreateInfo
	{
		public:
			SessionCreateInfo();
			explicit SessionCreateInfo(SystemId systemId);
			
			constexpr operator const XrSessionCreateInfo &() const;
			
			constexpr const void *GetNext() const;
			constexpr void SetNext(const void *next);
			
			// TODO: Flags
			
			SystemId GetSystemId() const;
			void SetSystemId(SystemId systemId);
		private:
			XrSessionCreateInfo mInternal;
	};
	
	inline SessionCreateInfo::SessionCreateInfo() :
		SessionCreateInfo(nullptr)
	{
	}
	
	inline SessionCreateInfo::SessionCreateInfo(SystemId systemId) :
		mInternal({ XR_TYPE_SESSION_CREATE_INFO })
	{
		SetNext(nullptr);
		mInternal.createFlags = 0;
		SetSystemId(systemId);
	}
	
	inline constexpr SessionCreateInfo::operator const XrSessionCreateInfo &() const
	{
		return mInternal;
	}
	
	inline constexpr const void *SessionCreateInfo::GetNext() const
	{
		return mInternal.next;
	}
	
	inline constexpr void SessionCreateInfo::SetNext(const void *next)
	{
		mInternal.next = next;
	}
	
	inline SystemId SessionCreateInfo::GetSystemId() const
	{
		return mInternal.systemId;
	}
	
	inline void SessionCreateInfo::SetSystemId(SystemId systemId)
	{
		mInternal.systemId = systemId;
	}
}

#endif
