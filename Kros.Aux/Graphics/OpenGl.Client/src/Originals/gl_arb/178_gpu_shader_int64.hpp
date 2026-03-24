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

#ifndef Kros_Aux_Graphics_OpenGl_detail_gl_arb_178_hpp
#define Kros_Aux_Graphics_OpenGl_detail_gl_arb_178_hpp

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
	namespace gl_arb_178
	{
		// GetUniform
		DECLARE_ORIGINAL_GL_ARB(GetUniformi64v);
		DECLARE_ORIGINAL_GL_ARB(GetUniformui64v);
		DECLARE_ORIGINAL_GL_ARB(GetnUniformi64v);
		DECLARE_ORIGINAL_GL_ARB(GetnUniformui64v);

		// ProgramUniform
		DECLARE_ORIGINAL_GL_ARB(ProgramUniform1i64);
		DECLARE_ORIGINAL_GL_ARB(ProgramUniform1i64v);
		DECLARE_ORIGINAL_GL_ARB(ProgramUniform1ui64);
		DECLARE_ORIGINAL_GL_ARB(ProgramUniform1ui64v);
		DECLARE_ORIGINAL_GL_ARB(ProgramUniform2i64v);
		DECLARE_ORIGINAL_GL_ARB(ProgramUniform2ui64v);
		DECLARE_ORIGINAL_GL_ARB(ProgramUniform3i64v);
		DECLARE_ORIGINAL_GL_ARB(ProgramUniform3ui64v);
		DECLARE_ORIGINAL_GL_ARB(ProgramUniform4i64v);
		DECLARE_ORIGINAL_GL_ARB(ProgramUniform4ui64v);
	}
}
}
}
}
}
}

#endif
