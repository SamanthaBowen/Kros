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

#ifndef Kros_Aux_X11_GlContextVersion_hpp
#define Kros_Aux_X11_GlContextVersion_hpp

#include <GL/glcorearb.h>

#include "Version.hpp"

namespace Kros::Aux::X11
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
