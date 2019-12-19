#ifndef Xr_Events_SessionStateChangedEvent_hpp
#define Xr_Events_SessionStateChangedEvent_hpp

#include <openxr/openxr.h>

#include "../Event.hpp"
#include "../SessionState.hpp"
#include "../Time.hpp"

namespace Xr
{
	class SessionStateChangedEvent :
		public Event
	{
		public:
			SessionStateChangedEvent() = delete;
			
			explicit SessionStateChangedEvent(Event &&other);
			
			operator const XrEventDataSessionStateChanged &() const;
			
			// TODO: Session Reference?
			SessionState GetState() const;
			Time GetTime() const;
		protected:
			XrEventDataSessionStateChanged &GetInternal();
			const XrEventDataSessionStateChanged &GetInternal() const;
	};
	
	inline SessionStateChangedEvent::SessionStateChangedEvent(Event &&other) :
		Event(std::move(other))
	{
		if (GetType() != XR_TYPE_EVENT_DATA_SESSION_STATE_CHANGED)
			throw std::bad_cast();
	}
	
	inline SessionStateChangedEvent::operator const XrEventDataSessionStateChanged &() const
	{
		return GetInternal();
	}
	
	inline XrEventDataSessionStateChanged &SessionStateChangedEvent::GetInternal()
	{
		return *reinterpret_cast<XrEventDataSessionStateChanged *>(&Event::GetInternal());
	}
	
	inline const XrEventDataSessionStateChanged &SessionStateChangedEvent::GetInternal() const
	{
		return *reinterpret_cast<const XrEventDataSessionStateChanged *>(&Event::GetInternal());
	}
	
	inline SessionState SessionStateChangedEvent::GetState() const
	{
		return GetInternal().state;
	}
	
	inline Time SessionStateChangedEvent::GetTime() const
	{
		return GetInternal().time;
	}
}

#endif
