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
