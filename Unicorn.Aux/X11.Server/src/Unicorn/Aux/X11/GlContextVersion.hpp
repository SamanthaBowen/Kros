#ifndef Unicorn_Aux_X11_GlContextVersion_hpp
#define Unicorn_Aux_X11_GlContextVersion_hpp

#include <GL/glcorearb.h>

#include "Version.hpp"

namespace Unicorn::Aux::X11
{
	enum class GlProfile
	{
		Pre3_2			= 0,
		Core			= GL_CONTEXT_CORE_PROFILE_BIT,
		Compatibility	= GL_CONTEXT_COMPATIBILITY_PROFILE_BIT,
	};

	struct GlContextVersionMask
	{
		Version2i Version;
		GlProfile ProfileMask;

		GlContextVersionMask();
		constexpr GlContextVersionMask(Version2i version, GlProfile profileMask);
	};

	inline GlContextVersionMask::GlContextVersionMask() :
		Version(),
		ProfileMask()
	{
	}

	inline constexpr GlContextVersionMask::GlContextVersionMask(Version2i version, GlProfile profileMask) :
		Version(version),
		ProfileMask(profileMask)
	{
	}
}

#endif
