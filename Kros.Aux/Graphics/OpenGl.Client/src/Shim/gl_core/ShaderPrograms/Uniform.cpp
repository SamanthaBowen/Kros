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

#include <iostream>
#include <Kros/Utils/Plusplus.hpp>

#include "Implementation/Context.hpp"
#include "Implementation/ProcedureMap.hpp"
#include <GL/glcorearb.h>

using namespace std;
using namespace Kros::Utils::Plusplus;

using namespace Kros::Aux::Graphics::OpenGl;
using namespace Kros::Aux::Graphics::OpenGl::detail;

inline static auto GetCurrentProgram()
{
	return Context::GetCurrent()->GetShaderLayer()->GetCurrentProgram();
}

extern "C"
{
	void glUniform1f(GLint location, GLfloat v0)
	{
		GetCurrentProgram().SetUniform(location, v0);
	}

	void glUniform2f(GLint location, GLfloat v0, GLfloat v1)
	{
		GetCurrentProgram().SetUniform(location, {v0, v1});
	}

	void glUniform3f(GLint location, GLfloat v0, GLfloat v1, GLfloat v2)
	{
		GetCurrentProgram().SetUniform(location, {v0, v1, v2});
	}

	void glUniform4f(GLint location, GLfloat v0, GLfloat v1, GLfloat v2, GLfloat v3)
	{
		GetCurrentProgram().SetUniform(location, {v0, v1, v2, v3});
	}

	void glUniform1i(GLint location, GLint v0)
	{
		GetCurrentProgram().SetUniform(location, v0);
	}

	void glUniform2i(GLint location, GLint v0, GLint v1)
	{
		GetCurrentProgram().SetUniform(location, {v0, v1});
	}

	void glUniform3i(GLint location, GLint v0, GLint v1, GLint v2)
	{
		GetCurrentProgram().SetUniform(location, {v0, v1, v2});
	}

	void glUniform4i(GLint location, GLint v0, GLint v1, GLint v2, GLint v3)
	{
		GetCurrentProgram().SetUniform(location, {v0, v1, v2, v3});
	}

	void glUniform1ui(GLint location, GLuint v0)
	{
		GetCurrentProgram().SetUniform(location, v0);
	}

	void glUniform2ui(GLint location, GLuint v0, GLuint v1)
	{
		GetCurrentProgram().SetUniform(location, {v0, v1});
	}

	void glUniform3ui(GLint location, GLuint v0, GLuint v1, GLuint v2)
	{
		GetCurrentProgram().SetUniform(location, {v0, v1, v2});
	}

	void glUniform4ui(GLint location, GLuint v0, GLuint v1, GLuint v2, GLuint v3)
	{
		GetCurrentProgram().SetUniform(location, {v0, v1, v2, v3});
	}

	void glUniform1fv(GLint location, GLsizei count, const GLfloat *value)
	{
		GetCurrentProgram().SetUniform(location, value, count);
	}

	void glUniform2fv(GLint location, GLsizei count, const GLfloat *value)
	{
		GetCurrentProgram().SetUniform(location, &as_array<2>(value), count);
	}

	void glUniform3fv(GLint location, GLsizei count, const GLfloat *value)
	{
		GetCurrentProgram().SetUniform(location, &as_array<3>(value), count);
	}

	void glUniform4fv(GLint location, GLsizei count, const GLfloat *value)
	{
		GetCurrentProgram().SetUniform(location, &as_array<4>(value), count);
	}

	void glUniform1iv(GLint location, GLsizei count, const GLint *value)
	{
		GetCurrentProgram().SetUniform(location, value, count);
	}

	void glUniform2iv(GLint location, GLsizei count, const GLint *value)
	{
		GetCurrentProgram().SetUniform(location, &as_array<2>(value), count);
	}

	void glUniform3iv(GLint location, GLsizei count, const GLint *value)
	{
		GetCurrentProgram().SetUniform(location, &as_array<3>(value), count);
	}

	void glUniform4iv(GLint location, GLsizei count, const GLint *value)
	{
		GetCurrentProgram().SetUniform(location, &as_array<4>(value), count);
	}

	void glUniform1uiv(GLint location, GLsizei count, const GLuint *value)
	{
		GetCurrentProgram().SetUniform(location, value, count);
	}

	void glUniform2uiv(GLint location, GLsizei count, const GLuint *value)
	{
		GetCurrentProgram().SetUniform(location, &as_array<2>(value), count);
	}

	void glUniform3uiv(GLint location, GLsizei count, const GLuint *value)
	{
		GetCurrentProgram().SetUniform(location, &as_array<3>(value), count);
	}

	void glUniform4uiv(GLint location, GLsizei count, const GLuint *value)
	{
		GetCurrentProgram().SetUniform(location, &as_array<4>(value), count);
	}
}

#define DEFINE_PROCEDURE(name) static Kros::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glUniform1f);
DEFINE_PROCEDURE(glUniform2f);
DEFINE_PROCEDURE(glUniform3f);
DEFINE_PROCEDURE(glUniform4f);
DEFINE_PROCEDURE(glUniform1i);
DEFINE_PROCEDURE(glUniform2i);
DEFINE_PROCEDURE(glUniform3i);
DEFINE_PROCEDURE(glUniform4i);
DEFINE_PROCEDURE(glUniform1ui);
DEFINE_PROCEDURE(glUniform2ui);
DEFINE_PROCEDURE(glUniform3ui);
DEFINE_PROCEDURE(glUniform4ui);
DEFINE_PROCEDURE(glUniform1fv);
DEFINE_PROCEDURE(glUniform2fv);
DEFINE_PROCEDURE(glUniform3fv);
DEFINE_PROCEDURE(glUniform4fv);
DEFINE_PROCEDURE(glUniform1iv);
DEFINE_PROCEDURE(glUniform2iv);
DEFINE_PROCEDURE(glUniform3iv);
DEFINE_PROCEDURE(glUniform4iv);
DEFINE_PROCEDURE(glUniform1uiv);
DEFINE_PROCEDURE(glUniform2uiv);
DEFINE_PROCEDURE(glUniform3uiv);
DEFINE_PROCEDURE(glUniform4uiv);
