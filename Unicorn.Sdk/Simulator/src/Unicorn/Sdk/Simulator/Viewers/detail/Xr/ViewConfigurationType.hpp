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
