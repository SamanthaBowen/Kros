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

#ifndef Xr_FrameState_hpp
#define Xr_FrameState_hpp

#include <openxr/openxr.h>

#include "Time.hpp"
#include "Duration.hpp"

namespace Xr
{
	class FrameState
	{
		public:
			constexpr FrameState();
			
			constexpr operator XrFrameState &();
			constexpr operator const XrFrameState &() const;
			
			constexpr void *GetNext() const;
			constexpr void SetNext(void *next);
			
			constexpr Time GetPredictedDisplayTime() const;
			constexpr void SetPredictedDisplayTime(Time predictedDisplayTime);
			
			constexpr Duration GetPredictedDisplayPeriod() const;
			constexpr void SetPredictedDisplayPeriod(Duration predictedDisplayPeriod);
			
			constexpr bool GetShouldRender() const;
			constexpr void SetShouldRender(bool shouldRender);
		private:
			XrFrameState mInternal;
	};
	
	inline constexpr FrameState::FrameState() :
		mInternal({ XR_TYPE_FRAME_STATE })
	{
		SetNext(nullptr);
	}
	
	inline constexpr FrameState::operator XrFrameState &()
	{
		return mInternal;
	}
	
	inline constexpr FrameState::operator const XrFrameState &() const
	{
		return mInternal;
	}
	
	inline constexpr void *FrameState::GetNext() const
	{
		return mInternal.next;
	}
	
	inline constexpr void FrameState::SetNext(void *next)
	{
		mInternal.next = next;
	}
	
	inline constexpr Time FrameState::GetPredictedDisplayTime() const
	{
		return mInternal.predictedDisplayTime;
	}
	
	inline constexpr void FrameState::SetPredictedDisplayTime(Time predictedDisplayTime)
	{
		mInternal.predictedDisplayTime = predictedDisplayTime;
	}
	
	inline constexpr Duration FrameState::GetPredictedDisplayPeriod() const
	{
		return mInternal.predictedDisplayPeriod;
	}
	
	inline constexpr void FrameState::SetPredictedDisplayPeriod(Duration predictedDisplayPeriod)
	{
		mInternal.predictedDisplayPeriod = predictedDisplayPeriod;
	}
	
	inline constexpr bool FrameState::GetShouldRender() const
	{
		return mInternal.shouldRender;
	}
	
	inline constexpr void FrameState::SetShouldRender(bool shouldRender)
	{
		mInternal.shouldRender = shouldRender ? XR_TRUE : XR_FALSE;
	}
}

#endif
