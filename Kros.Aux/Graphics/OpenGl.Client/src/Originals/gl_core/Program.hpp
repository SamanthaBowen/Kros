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

#ifndef Kros_Aux_Graphics_OpenGl_detail_gl_core_Program_hpp
#define Kros_Aux_Graphics_OpenGl_detail_gl_core_Program_hpp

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
		// General
		DECLARE_ORIGINAL_GL(AttachShader);
		DECLARE_ORIGINAL_GL(BindAttribLocation);
		DECLARE_ORIGINAL_GL(BindFragDataLocation);
		DECLARE_ORIGINAL_GL(BindFragDataLocationIndexed);
		DECLARE_ORIGINAL_GL(CreateProgram);
		DECLARE_ORIGINAL_GL(DeleteProgram);
		DECLARE_ORIGINAL_GL(DetachShader);
		DECLARE_ORIGINAL_GL(GetActiveUniform);
		DECLARE_ORIGINAL_GL(GetAttachedShaders);
		DECLARE_ORIGINAL_GL(GetAttribLocation);
		DECLARE_ORIGINAL_GL(GetProgramiv);
		DECLARE_ORIGINAL_GL(GetProgramInfoLog);
		DECLARE_ORIGINAL_GL(GetUniformfv);
		DECLARE_ORIGINAL_GL(GetUniformiv);
		DECLARE_ORIGINAL_GL(GetUniformuiv);
		DECLARE_ORIGINAL_GL(GetUniformdv);
		DECLARE_ORIGINAL_GL(GetnUniformfv);
		DECLARE_ORIGINAL_GL(GetnUniformiv);
		DECLARE_ORIGINAL_GL(GetnUniformuiv);
		DECLARE_ORIGINAL_GL(GetnUniformdv);
		DECLARE_ORIGINAL_GL(GetUniformLocation);
		DECLARE_ORIGINAL_GL(LinkProgram);
		DECLARE_ORIGINAL_GL(ProgramParameteri);
		DECLARE_ORIGINAL_GL(TransformFeedbackVaryings);
		DECLARE_ORIGINAL_GL(UseProgram);
		DECLARE_ORIGINAL_GL(ValidateProgram);

		// Uniforms
		DECLARE_ORIGINAL_GL(ProgramUniform1f);
		DECLARE_ORIGINAL_GL(ProgramUniform2f);
		DECLARE_ORIGINAL_GL(ProgramUniform3f);
		DECLARE_ORIGINAL_GL(ProgramUniform4f);
		DECLARE_ORIGINAL_GL(ProgramUniform1i);
		DECLARE_ORIGINAL_GL(ProgramUniform2i);
		DECLARE_ORIGINAL_GL(ProgramUniform3i);
		DECLARE_ORIGINAL_GL(ProgramUniform4i);
		DECLARE_ORIGINAL_GL(ProgramUniform1ui);
		DECLARE_ORIGINAL_GL(ProgramUniform2ui);
		DECLARE_ORIGINAL_GL(ProgramUniform3ui);
		DECLARE_ORIGINAL_GL(ProgramUniform4ui);
		DECLARE_ORIGINAL_GL(ProgramUniform1fv);
		DECLARE_ORIGINAL_GL(ProgramUniform2fv);
		DECLARE_ORIGINAL_GL(ProgramUniform3fv);
		DECLARE_ORIGINAL_GL(ProgramUniform4fv);
		DECLARE_ORIGINAL_GL(ProgramUniform1iv);
		DECLARE_ORIGINAL_GL(ProgramUniform2iv);
		DECLARE_ORIGINAL_GL(ProgramUniform3iv);
		DECLARE_ORIGINAL_GL(ProgramUniform4iv);
		DECLARE_ORIGINAL_GL(ProgramUniform1uiv);
		DECLARE_ORIGINAL_GL(ProgramUniform2uiv);
		DECLARE_ORIGINAL_GL(ProgramUniform3uiv);
		DECLARE_ORIGINAL_GL(ProgramUniform4uiv);
		DECLARE_ORIGINAL_GL(ProgramUniformMatrix2fv);
		DECLARE_ORIGINAL_GL(ProgramUniformMatrix3fv);
		DECLARE_ORIGINAL_GL(ProgramUniformMatrix4fv);
	}
}
}
}
}
}
}

#endif
