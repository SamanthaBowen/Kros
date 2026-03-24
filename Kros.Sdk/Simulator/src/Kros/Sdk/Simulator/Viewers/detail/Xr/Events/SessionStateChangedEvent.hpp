/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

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
