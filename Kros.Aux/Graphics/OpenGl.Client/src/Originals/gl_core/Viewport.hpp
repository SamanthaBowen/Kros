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

#ifndef Kros_Aux_Graphics_OpenGl_detail_gl_core_Viewport_hpp
#define Kros_Aux_Graphics_OpenGl_detail_gl_core_Viewport_hpp

#define GL_GLEXT_PROTOTYPES

#include <type_traits>
#include <GL/glcorearb.h>

#include "Originals/Macros.hpp"

namespace Kros
{
namespace Aux
{
namespace Graphics
{
namespace OpenGl
{
namespace detail
{
namespace Originals
{
	namespace gl_core
	{
		// Viewport
		DECLARE_ORIGINAL_GL(ClipControl);
		DECLARE_ORIGINAL_GL(DepthRange);
		DECLARE_ORIGINAL_GL(DepthRangef);
		DECLARE_ORIGINAL_GL(DepthRangeIndexed);
		DECLARE_ORIGINAL_GL(ScissorIndexed);
		DECLARE_ORIGINAL_GL(ScissorIndexedv);
		DECLARE_ORIGINAL_GL(ViewportIndexedf);
		DECLARE_ORIGINAL_GL(ViewportIndexedfv);
	}
}
}
}
}
}
}

#endif
