#ifndef Xr_InstanceProperties_hpp
#define Xr_InstanceProperties_hpp

#include <string_view>
#include <openxr/openxr.h>

#include "Extension.hpp"
#include "Result.hpp"
#include "Version.hpp"

namespace Xr
{
	class InstanceProperties
	{
		public:
			InstanceProperties();
			constexpr InstanceProperties(const XrInstanceProperties &internal);
			
			constexpr operator XrInstanceProperties &();
			constexpr operator const XrInstanceProperties &() const;
			
			constexpr std::string_view GetRuntimeName() const;
			constexpr Version GetRuntimeVersion() const;
		private:
			XrInstanceProperties mInternal;
	};
	
	inline InstanceProperties::InstanceProperties() :
		mInternal({ XR_TYPE_INSTANCE_PROPERTIES })
	{
	}
	
	inline constexpr InstanceProperties::InstanceProperties(const XrInstanceProperties &internal) :
		mInternal(internal)
	{
	}
	
	inline constexpr InstanceProperties::operator XrInstanceProperties &()
	{
		return mInternal;
	}
	
	inline constexpr InstanceProperties::operator const XrInstanceProperties &() const
	{
		return mInternal;
	}
	
	inline constexpr std::string_view InstanceProperties::GetRuntimeName() const
	{
		return mInternal.runtimeName;
	}
	
	inline constexpr Version InstanceProperties::GetRuntimeVersion() const
	{
		return mInternal.runtimeVersion;
	}
}

#endif
