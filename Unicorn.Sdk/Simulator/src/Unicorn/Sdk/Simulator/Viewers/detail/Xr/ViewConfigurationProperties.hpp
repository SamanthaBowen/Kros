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
