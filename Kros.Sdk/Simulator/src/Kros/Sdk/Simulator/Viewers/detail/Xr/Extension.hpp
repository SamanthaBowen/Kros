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

#ifndef Xr_Extension_hpp
#define Xr_Extension_hpp

#include <string_view>
#include <openxr/openxr.h>

#include "Result.hpp"
#include "Version.hpp"
#include "detail/Enumerator.hpp"

namespace Xr
{
	class Extension
	{
		public:
			Extension(const XrExtensionProperties &internal);
			
			operator const XrExtensionProperties &() const;
			
			constexpr std::string_view GetName() const;
			constexpr uint32_t GetVersion() const;
		private:
			XrExtensionProperties mInternal;
	};
	
	inline std::vector<Extension> GetInstanceExtensions(Result &result)
	{
		return detail::EnumerateStructs<Extension, XrExtensionProperties, xrEnumerateInstanceExtensionProperties, XR_TYPE_EXTENSION_PROPERTIES>(result, nullptr);
	}
	
	inline std::vector<Extension> GetInstanceExtensions()
	{
		Result result;
		auto extensions = GetInstanceExtensions(result);
		
		if (result != XR_SUCCESS)
			throw std::system_error(make_error_code(result));
		
		return extensions;
	}
	
	inline Extension::Extension(const XrExtensionProperties &internal) :
		mInternal(internal)
	{
	}
	
	inline Extension::operator const XrExtensionProperties &() const
	{
		return mInternal;
	}
	
	inline constexpr std::string_view Extension::GetName() const
	{
		return mInternal.extensionName;
	}
	
	inline constexpr uint32_t Extension::GetVersion() const
	{
		return mInternal.extensionVersion;
	}
}

#endif
