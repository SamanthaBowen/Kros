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

#ifndef Kros_Aux_Graphics_OpenGl_detail_gl_core_VertexArrayObjects_hpp
#define Kros_Aux_Graphics_OpenGl_detail_gl_core_VertexArrayObjects_hpp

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
		// Vertex Array Objects
		DECLARE_ORIGINAL_GL(BindVertexArray);
		DECLARE_ORIGINAL_GL(BindVertexBuffer);
		DECLARE_ORIGINAL_GL(DeleteVertexArrays);
		DECLARE_ORIGINAL_GL(DisableVertexAttribArray);
		DECLARE_ORIGINAL_GL(EnableVertexAttribArray);
		DECLARE_ORIGINAL_GL(GenVertexArrays);
		DECLARE_ORIGINAL_GL(VertexAttribBinding);
		DECLARE_ORIGINAL_GL(VertexAttribFormat);
		DECLARE_ORIGINAL_GL(VertexAttribIFormat);
		DECLARE_ORIGINAL_GL(VertexAttribLFormat);
		DECLARE_ORIGINAL_GL(VertexAttribPointer);
		DECLARE_ORIGINAL_GL(VertexAttribIPointer);
		DECLARE_ORIGINAL_GL(VertexAttribLPointer);
	}
}
}
}
}
}
}

#endif
