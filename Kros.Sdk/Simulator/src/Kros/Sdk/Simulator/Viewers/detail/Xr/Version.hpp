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

#ifndef Xr_Version_hpp
#define Xr_Version_hpp

#include <openxr/openxr.h>

namespace Xr
{
	class Version
	{
		public:
			static const Version OpenxrCurrentApiVersion;
			
			Version() = default;
			constexpr Version(XrVersion internal);
			constexpr Version(uint16_t major, uint16_t minor, uint32_t patch = 0);
			
			constexpr operator XrVersion() const;
			
			constexpr bool operator <(Version rhs);
			constexpr bool operator <=(Version rhs);
			constexpr bool operator >=(Version rhs);
			
			constexpr uint16_t GetMajor() const;
			constexpr uint16_t GetMinor() const;
			constexpr uint32_t GetPatch() const;
		private:
			XrVersion mInternal;
	};
	
	inline constexpr Version::Version(XrVersion internal) :
		mInternal(internal)
	{
	}
	
	inline constexpr const Version Version::OpenxrCurrentApiVersion = Version(XR_CURRENT_API_VERSION);
	
	inline constexpr Version::Version(uint16_t major, uint16_t minor, uint32_t patch) :
		mInternal(XR_MAKE_VERSION(major, minor, patch))
	{
	}
	
	inline constexpr Version::operator XrVersion() const
	{
		return mInternal;
	}
	
	inline constexpr bool Version::operator <(Version rhs)
	{
		// Because of how major and minor are laid out, we can just compare the whole value.
		return mInternal < rhs.mInternal;
	}
	
	inline constexpr bool Version::operator <=(Version rhs)
	{
		return mInternal <= rhs.mInternal;
	}
	
	inline constexpr bool Version::operator >=(Version rhs)
	{
		return mInternal >= rhs.mInternal;
	}
	
	inline constexpr uint16_t Version::GetMajor() const
	{
		return XR_VERSION_MAJOR(mInternal);
	}
	
	inline constexpr uint16_t Version::GetMinor() const
	{
		return XR_VERSION_MINOR(mInternal);
	}
	
	inline constexpr uint32_t Version::GetPatch() const
	{
		return XR_VERSION_PATCH(mInternal);
	}
}

#endif
