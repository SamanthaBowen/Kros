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

#ifndef Xr_EnvironmentBlendMode_hpp
#define Xr_EnvironmentBlendMode_hpp

#include <openxr/openxr.h>

namespace Xr
{
	class EnvironmentBlendMode
	{
		public:
			static constexpr auto Opaque = XR_ENVIRONMENT_BLEND_MODE_OPAQUE;
			static constexpr auto Additive = XR_ENVIRONMENT_BLEND_MODE_ADDITIVE;
			static constexpr auto AlphaBlend = XR_ENVIRONMENT_BLEND_MODE_ALPHA_BLEND;
			
			EnvironmentBlendMode() = default;
			constexpr EnvironmentBlendMode(XrEnvironmentBlendMode internal);
			
			constexpr operator XrEnvironmentBlendMode() const;
		private:
			XrEnvironmentBlendMode mInternal;
	};
	
	inline constexpr EnvironmentBlendMode::EnvironmentBlendMode(XrEnvironmentBlendMode internal) :
		mInternal(internal)
	{
	}
	
	inline constexpr EnvironmentBlendMode::operator XrEnvironmentBlendMode() const
	{
		return mInternal;
	}
}

#endif
