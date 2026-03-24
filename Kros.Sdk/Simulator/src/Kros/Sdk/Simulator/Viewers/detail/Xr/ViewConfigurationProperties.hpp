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

#ifndef Xr_ViewConfigurationProperties_hpp
#define Xr_ViewConfigurationProperties_hpp

#include <openxr/openxr.h>

#include "ViewConfigurationType.hpp"

namespace Xr
{
	class ViewConfigurationProperties
	{
		public:
			ViewConfigurationProperties();
			ViewConfigurationProperties(const XrViewConfigurationProperties &internal);
			
			operator XrViewConfigurationProperties &();
			operator const XrViewConfigurationProperties &() const;
			
			constexpr ViewConfigurationType GetViewConfigurationType() const;
			constexpr bool GetIsFovMutable() const;
		private:
			XrViewConfigurationProperties mInternal;
	};
	
	inline ViewConfigurationProperties::ViewConfigurationProperties() :
		mInternal({ XR_TYPE_VIEW_CONFIGURATION_PROPERTIES })
	{
	}
	
	inline ViewConfigurationProperties::ViewConfigurationProperties(const XrViewConfigurationProperties &internal) :
		mInternal(internal)
	{
	}
	
	inline ViewConfigurationProperties::operator XrViewConfigurationProperties &()
	{
		return mInternal;
	}
	
	inline ViewConfigurationProperties::operator const XrViewConfigurationProperties &() const
	{
		return mInternal;
	}
	
	inline constexpr ViewConfigurationType ViewConfigurationProperties::GetViewConfigurationType() const
	{
		return mInternal.viewConfigurationType;
	}
	
	inline constexpr bool ViewConfigurationProperties::GetIsFovMutable() const
	{
		return mInternal.fovMutable;
	}
}

#endif
