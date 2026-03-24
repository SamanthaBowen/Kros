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

#include <Kros/Utils/Plusplus.hpp>

#include "Implementation/Context.hpp"
#include "Implementation/ProcedureMap.hpp"
#include <GL/glcorearb.h>

using namespace std;
using namespace Kros::Utils::Plusplus;

using namespace Kros::Aux::Graphics::OpenGl;
using namespace Kros::Aux::Graphics::OpenGl::detail;

inline static auto GetProgram(GLuint program)
{
	return Context::GetCurrent()->GetShaderLayer()->GetProgram(program);
}

extern "C"
{
	void glProgramUniform1f(GLuint program, GLint location, GLfloat v0)
	{
		GetProgram(program).SetUniform(location, v0);
	}

	void glProgramUniform2f(GLuint program, GLint location, GLfloat v0, GLfloat v1)
	{
		GetProgram(program).SetUniform(location, {v0, v1});
	}

	void glProgramUniform3f(GLuint program, GLint location, GLfloat v0, GLfloat v1, GLfloat v2)
	{
		GetProgram(program).SetUniform(location, {v0, v1, v2});
	}

	void glProgramUniform4f(GLuint program, GLint location, GLfloat v0, GLfloat v1, GLfloat v2, GLfloat v3)
	{
		GetProgram(program).SetUniform(location, {v0, v1, v2, v3});
	}

	void glProgramUniform1i(GLuint program, GLint location, GLint v0)
	{
		GetProgram(program).SetUniform(location, v0);
	}

	void glProgramUniform2i(GLuint program, GLint location, GLint v0, GLint v1)
	{
		GetProgram(program).SetUniform(location, {v0, v1});
	}

	void glProgramUniform3i(GLuint program, GLint location, GLint v0, GLint v1, GLint v2)
	{
		GetProgram(program).SetUniform(location, {v0, v1, v2});
	}

	void glProgramUniform4i(GLuint program, GLint location, GLint v0, GLint v1, GLint v2, GLint v3)
	{
		GetProgram(program).SetUniform(location, {v0, v1, v2, v3});
	}

	void glProgramUniform1ui(GLuint program, GLint location, GLuint v0)
	{
		GetProgram(program).SetUniform(location, v0);
	}

	void glProgramUniform2ui(GLuint program, GLint location, GLuint v0, GLuint v1)
	{
		GetProgram(program).SetUniform(location, {v0, v1});
	}

	void glProgramUniform3ui(GLuint program, GLint location, GLuint v0, GLuint v1, GLuint v2)
	{
		GetProgram(program).SetUniform(location, {v0, v1, v2});
	}

	void glProgramUniform4ui(GLuint program, GLint location, GLuint v0, GLuint v1, GLuint v2, GLuint v3)
	{
		GetProgram(program).SetUniform(location, {v0, v1, v2, v3});
	}

	void glProgramUniform1fv(GLuint program, GLint location, GLsizei count, const GLfloat *value)
	{
		GetProgram(program).SetUniform(location, value, count);
	}

	void glProgramUniform2fv(GLuint program, GLint location, GLsizei count, const GLfloat *value)
	{
		GetProgram(program).SetUniform(location, &as_array<2>(value), count);
	}

	void glProgramUniform3fv(GLuint program, GLint location, GLsizei count, const GLfloat *value)
	{
		GetProgram(program).SetUniform(location, &as_array<3>(value), count);
	}

	void glProgramUniform4fv(GLuint program, GLint location, GLsizei count, const GLfloat *value)
	{
		GetProgram(program).SetUniform(location, &as_array<4>(value), count);
	}

	void glProgramUniform1iv(GLuint program, GLint location, GLsizei count, const GLint *value)
	{
		GetProgram(program).SetUniform(location, value, count);
	}

	void glProgramUniform2iv(GLuint program, GLint location, GLsizei count, const GLint *value)
	{
		GetProgram(program).SetUniform(location, &as_array<2>(value), count);
	}

	void glProgramUniform3iv(GLuint program, GLint location, GLsizei count, const GLint *value)
	{
		GetProgram(program).SetUniform(location, &as_array<3>(value), count);
	}

	void glProgramUniform4iv(GLuint program, GLint location, GLsizei count, const GLint *value)
	{
		GetProgram(program).SetUniform(location, &as_array<4>(value), count);
	}

	void glProgramUniform1uiv(GLuint program, GLint location, GLsizei count, const GLuint *value)
	{
		GetProgram(program).SetUniform(location, value, count);
	}

	void glProgramUniform2uiv(GLuint program, GLint location, GLsizei count, const GLuint *value)
	{
		GetProgram(program).SetUniform(location, &as_array<2>(value), count);
	}

	void glProgramUniform3uiv(GLuint program, GLint location, GLsizei count, const GLuint *value)
	{
		GetProgram(program).SetUniform(location, &as_array<3>(value), count);
	}

	void glProgramUniform4uiv(GLuint program, GLint location, GLsizei count, const GLuint *value)
	{
		GetProgram(program).SetUniform(location, &as_array<4>(value), count);
	}
}

#define DEFINE_PROCEDURE(name) static Kros::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glProgramUniform1f);
DEFINE_PROCEDURE(glProgramUniform2f);
DEFINE_PROCEDURE(glProgramUniform3f);
DEFINE_PROCEDURE(glProgramUniform4f);
DEFINE_PROCEDURE(glProgramUniform1i);
DEFINE_PROCEDURE(glProgramUniform2i);
DEFINE_PROCEDURE(glProgramUniform3i);
DEFINE_PROCEDURE(glProgramUniform4i);
DEFINE_PROCEDURE(glProgramUniform1ui);
DEFINE_PROCEDURE(glProgramUniform2ui);
DEFINE_PROCEDURE(glProgramUniform3ui);
DEFINE_PROCEDURE(glProgramUniform4ui);
DEFINE_PROCEDURE(glProgramUniform1fv);
DEFINE_PROCEDURE(glProgramUniform2fv);
DEFINE_PROCEDURE(glProgramUniform3fv);
DEFINE_PROCEDURE(glProgramUniform4fv);
DEFINE_PROCEDURE(glProgramUniform1iv);
DEFINE_PROCEDURE(glProgramUniform2iv);
DEFINE_PROCEDURE(glProgramUniform3iv);
DEFINE_PROCEDURE(glProgramUniform4iv);
DEFINE_PROCEDURE(glProgramUniform1uiv);
DEFINE_PROCEDURE(glProgramUniform2uiv);
DEFINE_PROCEDURE(glProgramUniform3uiv);
DEFINE_PROCEDURE(glProgramUniform4uiv);
