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

#ifndef Xr_SessionState_hpp
#define Xr_SessionState_hpp

#include <openxr/openxr.h>

namespace Xr
{
	class SessionState
	{
		public:
			// TODO: ...
			static constexpr XrSessionState Ready = XR_SESSION_STATE_READY;
			static constexpr XrSessionState Synchronized = XR_SESSION_STATE_SYNCHRONIZED;
			// TODO: ...
			static constexpr XrSessionState Stopping = XR_SESSION_STATE_STOPPING;
			// TODO: ...
			
			constexpr SessionState(XrSessionState other);
			
			constexpr operator XrSessionState() const;
			
			constexpr bool GetIsRunning() const;
			constexpr bool GetIsSynchronized() const;
			constexpr bool GetIsVisible() const;
			constexpr bool GetIsFocused() const;
		private:
			XrSessionState mInternal;
	};
	
	inline constexpr SessionState::SessionState(XrSessionState other) :
		mInternal(other)
	{
	}
	
	inline constexpr SessionState::operator XrSessionState() const
	{
		return mInternal;
	}
	
	inline constexpr bool SessionState::GetIsRunning() const
	{
		switch (mInternal)
		{
			case XR_SESSION_STATE_UNKNOWN:
				return false;
			case XR_SESSION_STATE_IDLE:
			case XR_SESSION_STATE_READY:
				return false;
			case XR_SESSION_STATE_SYNCHRONIZED:
			case XR_SESSION_STATE_VISIBLE:
			case XR_SESSION_STATE_FOCUSED:
				return true;
			case XR_SESSION_STATE_STOPPING:
			case XR_SESSION_STATE_LOSS_PENDING:
			case XR_SESSION_STATE_EXITING:
				return false;
			case XR_SESSION_STATE_MAX_ENUM:
				return false;
		}
	}
	
	inline constexpr bool SessionState::GetIsSynchronized() const
	{
		switch (mInternal)
		{
			case XR_SESSION_STATE_SYNCHRONIZED:
			case XR_SESSION_STATE_VISIBLE:
			case XR_SESSION_STATE_FOCUSED:
				return true;
			default:
				return false;
		}
	}
	
	inline constexpr bool SessionState::GetIsVisible() const
	{
		switch (mInternal)
		{
			case XR_SESSION_STATE_VISIBLE:
			case XR_SESSION_STATE_FOCUSED:
				return true;
			default:
				return false;
		}
	}
	
	inline constexpr bool SessionState::GetIsFocused() const
	{
		switch (mInternal)
		{
			case XR_SESSION_STATE_FOCUSED:
				return true;
			default:
				return false;
		}
	}
}

#endif
