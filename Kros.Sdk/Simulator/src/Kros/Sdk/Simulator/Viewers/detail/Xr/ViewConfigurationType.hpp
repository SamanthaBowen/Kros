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

#ifndef Xr_ViewConfigurationType_hpp
#define Xr_ViewConfigurationType_hpp

#include <openxr/openxr.h>

namespace Xr
{
	class ViewConfigurationType
	{
		public:
			static constexpr auto PrimaryMono = XR_VIEW_CONFIGURATION_TYPE_PRIMARY_MONO;
			static constexpr auto PrimaryStereo = XR_VIEW_CONFIGURATION_TYPE_PRIMARY_STEREO;
			// TODO: PrimaryQuadVarjo
			
			ViewConfigurationType() = default;
			constexpr ViewConfigurationType(XrViewConfigurationType internal);
			
			constexpr operator XrViewConfigurationType() const;
		private:
			XrViewConfigurationType mInternal;
	};
	
	inline constexpr ViewConfigurationType::ViewConfigurationType(XrViewConfigurationType internal) :
		mInternal(internal)
	{
	}
	
	inline constexpr ViewConfigurationType::operator XrViewConfigurationType() const
	{
		return mInternal;
	}
}

#endif
