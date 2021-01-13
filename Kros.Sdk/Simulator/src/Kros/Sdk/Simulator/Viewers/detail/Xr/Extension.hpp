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
