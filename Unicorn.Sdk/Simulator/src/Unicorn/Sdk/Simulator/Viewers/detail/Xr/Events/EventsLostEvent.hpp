#ifndef Xr_Events_EventsLostEvent_hpp
#define Xr_Events_EventsLostEvent_hpp

#include <openxr/openxr.h>

#include "../Event.hpp"

namespace Xr
{
	class EventsLostEvent :
		public Event
	{
		public:
			EventsLostEvent() = delete;
			
			explicit EventsLostEvent(Event &&other);
			
			operator const XrEventDataEventsLost &() const;
			
			uint32_t GetLostEventCount() const;
		protected:
			XrEventDataEventsLost &GetInternal();
			const XrEventDataEventsLost &GetInternal() const;
	};
	
	inline EventsLostEvent::EventsLostEvent(Event &&other) :
		Event(std::move(other))
	{
		if (GetType() != XR_TYPE_EVENT_DATA_EVENTS_LOST)
			throw std::bad_cast();
	}
	
	inline EventsLostEvent::operator const XrEventDataEventsLost &() const
	{
		return GetInternal();
	}
	
	inline XrEventDataEventsLost &EventsLostEvent::GetInternal()
	{
		return *reinterpret_cast<XrEventDataEventsLost *>(&Event::GetInternal());
	}
	
	inline const XrEventDataEventsLost &EventsLostEvent::GetInternal() const
	{
		return *reinterpret_cast<const XrEventDataEventsLost *>(&Event::GetInternal());
	}
	
	inline uint32_t EventsLostEvent::GetLostEventCount() const
	{
		return GetInternal().lostEventCount;
	}
}

#endif
