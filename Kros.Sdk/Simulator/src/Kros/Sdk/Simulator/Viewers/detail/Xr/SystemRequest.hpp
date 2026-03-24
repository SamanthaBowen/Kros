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

#ifndef Xr_SystemRequest_hpp
#define Xr_SystemRequest_hpp

#include <openxr/openxr.h>

namespace Xr
{
	using FormFactor = XrFormFactor;
	
	class SystemRequest
	{
		public:
			SystemRequest();
			constexpr SystemRequest(const XrSystemGetInfo &internal);
			SystemRequest(FormFactor formFactor);
			
			constexpr operator const XrSystemGetInfo &() const;
			
			// TODO: const void* next
			
			constexpr FormFactor GetFormFactor() const;
			constexpr void SetFormFactor(FormFactor formFactor);
		private:
			XrSystemGetInfo mInternal;
	};
	
	SystemRequest::SystemRequest() :
		mInternal({ XR_TYPE_SYSTEM_GET_INFO })
	{
	}
	
	inline constexpr SystemRequest::SystemRequest(const XrSystemGetInfo &internal) :
		mInternal(internal)
	{
	}
	
	SystemRequest::SystemRequest(FormFactor formFactor) :
		mInternal({ XR_TYPE_SYSTEM_GET_INFO })
	{
		mInternal.formFactor = formFactor;
	}
	
	inline constexpr SystemRequest::operator const XrSystemGetInfo &() const
	{
		return mInternal;
	}
	
	inline constexpr FormFactor SystemRequest::GetFormFactor() const
	{
		return mInternal.formFactor;
	}
	
	inline constexpr void SystemRequest::SetFormFactor(FormFactor formFactor)
	{
		mInternal.formFactor = formFactor;
	}
}

#endif
