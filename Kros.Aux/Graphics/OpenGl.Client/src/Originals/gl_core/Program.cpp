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

#include "Program.hpp"

#include "../Libraries.hpp"

using namespace std;
using namespace Kros::Aux::Graphics::OpenGl::detail::Originals;

#define DEFINE_ORIGINAL_GL(name) decltype(gl_core:: name) gl_core::name = GetOriginalGl< std::remove_pointer_t<decltype(gl_core:: name)> >("gl" #name)

// Program
DEFINE_ORIGINAL_GL(AttachShader);
DEFINE_ORIGINAL_GL(BindAttribLocation);
DEFINE_ORIGINAL_GL(BindFragDataLocation);
DEFINE_ORIGINAL_GL(BindFragDataLocationIndexed);
DEFINE_ORIGINAL_GL(CreateProgram);
DEFINE_ORIGINAL_GL(DeleteProgram);
DEFINE_ORIGINAL_GL(DetachShader);
DEFINE_ORIGINAL_GL(GetActiveUniform);
DEFINE_ORIGINAL_GL(GetAttachedShaders);
DEFINE_ORIGINAL_GL(GetAttribLocation);
DEFINE_ORIGINAL_GL(GetProgramiv);
DEFINE_ORIGINAL_GL(GetProgramInfoLog);
DEFINE_ORIGINAL_GL(GetUniformfv);
DEFINE_ORIGINAL_GL(GetUniformiv);
DEFINE_ORIGINAL_GL(GetUniformuiv);
DEFINE_ORIGINAL_GL(GetUniformdv);
DEFINE_ORIGINAL_GL(GetnUniformfv);
DEFINE_ORIGINAL_GL(GetnUniformiv);
DEFINE_ORIGINAL_GL(GetnUniformuiv);
DEFINE_ORIGINAL_GL(GetnUniformdv);
DEFINE_ORIGINAL_GL(GetUniformLocation);
DEFINE_ORIGINAL_GL(LinkProgram);
DEFINE_ORIGINAL_GL(ProgramParameteri);
DEFINE_ORIGINAL_GL(TransformFeedbackVaryings);
DEFINE_ORIGINAL_GL(UseProgram);
DEFINE_ORIGINAL_GL(ValidateProgram);

// Program Uniforms
DEFINE_ORIGINAL_GL(ProgramUniform1f);
DEFINE_ORIGINAL_GL(ProgramUniform2f);
DEFINE_ORIGINAL_GL(ProgramUniform3f);
DEFINE_ORIGINAL_GL(ProgramUniform4f);
DEFINE_ORIGINAL_GL(ProgramUniform1i);
DEFINE_ORIGINAL_GL(ProgramUniform2i);
DEFINE_ORIGINAL_GL(ProgramUniform3i);
DEFINE_ORIGINAL_GL(ProgramUniform4i);
DEFINE_ORIGINAL_GL(ProgramUniform1ui);
DEFINE_ORIGINAL_GL(ProgramUniform2ui);
DEFINE_ORIGINAL_GL(ProgramUniform3ui);
DEFINE_ORIGINAL_GL(ProgramUniform4ui);
DEFINE_ORIGINAL_GL(ProgramUniform1fv);
DEFINE_ORIGINAL_GL(ProgramUniform2fv);
DEFINE_ORIGINAL_GL(ProgramUniform3fv);
DEFINE_ORIGINAL_GL(ProgramUniform4fv);
DEFINE_ORIGINAL_GL(ProgramUniform1iv);
DEFINE_ORIGINAL_GL(ProgramUniform2iv);
DEFINE_ORIGINAL_GL(ProgramUniform3iv);
DEFINE_ORIGINAL_GL(ProgramUniform4iv);
DEFINE_ORIGINAL_GL(ProgramUniform1uiv);
DEFINE_ORIGINAL_GL(ProgramUniform2uiv);
DEFINE_ORIGINAL_GL(ProgramUniform3uiv);
DEFINE_ORIGINAL_GL(ProgramUniform4uiv);
DEFINE_ORIGINAL_GL(ProgramUniformMatrix2fv);
DEFINE_ORIGINAL_GL(ProgramUniformMatrix3fv);
DEFINE_ORIGINAL_GL(ProgramUniformMatrix4fv);
