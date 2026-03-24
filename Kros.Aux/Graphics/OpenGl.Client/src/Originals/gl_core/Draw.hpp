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

#ifndef Kros_Aux_Graphics_OpenGl_detail_gl_core_Draw_hpp
#define Kros_Aux_Graphics_OpenGl_detail_gl_core_Draw_hpp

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
		DECLARE_ORIGINAL_GL(DrawArraysInstancedBaseInstance);
		DECLARE_ORIGINAL_GL(DrawArraysIndirect);

		DECLARE_ORIGINAL_GL(DrawElements);
		DECLARE_ORIGINAL_GL(DrawElementsBaseVertex);

		DECLARE_ORIGINAL_GL(DrawRangeElements);
		DECLARE_ORIGINAL_GL(DrawRangeElementsBaseVertex);

		DECLARE_ORIGINAL_GL(MultiDrawArrays);
		DECLARE_ORIGINAL_GL(MultiDrawArraysIndirect);
		DECLARE_ORIGINAL_GL(MultiDrawArraysIndirectCount);

		DECLARE_ORIGINAL_GL(MultiDrawElements);
		DECLARE_ORIGINAL_GL(MultiDrawElementsIndirect);
		DECLARE_ORIGINAL_GL(MultiDrawElementsIndirectCount);
	}
}
}
}
}
}
}

#endif
