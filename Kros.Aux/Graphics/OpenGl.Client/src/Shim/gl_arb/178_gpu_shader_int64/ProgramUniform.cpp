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

#define GL_GLEXT_PROTOTYPES
#include <GL/glcorearb.h>

using namespace std;
using namespace Kros::Utils::Plusplus;

using namespace Kros::Aux::Graphics::OpenGl;
using namespace Kros::Aux::Graphics::OpenGl::detail;

static inline ShaderLayer *GetShaderLayer()
{
	return Context::GetCurrent()->GetShaderLayer();
}

static inline auto GetProgram(GLuint program)
{
	return GetShaderLayer()->GetProgram(program);
}

extern "C"
{
	void glProgramUniform1i64ARB(GLuint program, GLint location, GLint64 v0)
	{
		GetProgram(program).SetUniform(location, v0);
	}

	void glProgramUniform1ui64ARB(GLuint program, GLint location, GLuint64 v0)
	{
		GetProgram(program).SetUniform(location, v0);
	}

	void glProgramUniform2i64ARB(GLuint program, GLint location, GLint64 v0, GLint64 v1)
	{
		GetProgram(program).SetUniform(location, {v0, v1});
	}

	void glProgramUniform2ui64ARB(GLuint program, GLint location, GLuint64 v0, GLuint64 v1)
	{
		GetProgram(program).SetUniform(location, {v0, v1});
	}

	void glProgramUniform3i64ARB(GLuint program, GLint location, GLint64 v0, GLint64 v1, GLint64 v2)
	{
		GetProgram(program).SetUniform(location, {v0, v1, v2});
	}

	void glProgramUniform3ui64ARB(GLuint program, GLint location, GLuint64 v0, GLuint64 v1, GLuint64 v2)
	{
		GetProgram(program).SetUniform(location, {v0, v1, v2});
	}

	void glProgramUniform4i64ARB(GLuint program, GLint location, GLint64 v0, GLint64 v1, GLint64 v2, GLint64 v3)
	{
		GetProgram(program).SetUniform(location, {v0, v1, v2, v3});
	}

	void glProgramUniform4ui64ARB(GLuint program, GLint location, GLuint64 v0, GLuint64 v1, GLuint64 v2, GLuint64 v3)
	{
		GetProgram(program).SetUniform(location, {v0, v1, v2, v3});
	}

	void glProgramUniform1i64vARB(GLuint program, GLint location, GLsizei count, const GLint64 *value)
	{
		GetProgram(program).SetUniform(location, value, count);
	}

	void glProgramUniform1ui64vARB(GLuint program, GLint location, GLsizei count, const GLuint64 *value)
	{
		GetProgram(program).SetUniform(location, value, count);
	}

	void glProgramUniform2i64vARB(GLuint program, GLint location, GLsizei count, const GLint64 *value)
	{
		GetProgram(program).SetUniform(location, &as_array<2>(value), count);
	}

	void glProgramUniform2ui64vARB(GLuint program, GLint location, GLsizei count, const GLuint64 *value)
	{
		GetProgram(program).SetUniform(location, &as_array<2>(value), count);
	}

	void glProgramUniform3i64vARB(GLuint program, GLint location, GLsizei count, const GLint64 *value)
	{
		GetProgram(program).SetUniform(location, &as_array<3>(value), count);
	}

	void glProgramUniform3ui64vARB(GLuint program, GLint location, GLsizei count, const GLuint64 *value)
	{
		GetProgram(program).SetUniform(location, &as_array<3>(value), count);
	}

	void glProgramUniform4i64vARB(GLuint program, GLint location, GLsizei count, const GLint64 *value)
	{
		GetProgram(program).SetUniform(location, &as_array<4>(value), count);
	}

	void glProgramUniform4ui64vARB(GLuint program, GLint location, GLsizei count, const GLuint64 *value)
	{
		GetProgram(program).SetUniform(location, &as_array<4>(value), count);
	}
}

#define DEFINE_PROCEDURE(name) static Kros::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glProgramUniform1i64ARB);
DEFINE_PROCEDURE(glProgramUniform1i64vARB);
DEFINE_PROCEDURE(glProgramUniform1ui64ARB);
DEFINE_PROCEDURE(glProgramUniform1ui64vARB);
DEFINE_PROCEDURE(glProgramUniform2i64ARB);
DEFINE_PROCEDURE(glProgramUniform2i64vARB);
DEFINE_PROCEDURE(glProgramUniform2ui64ARB);
DEFINE_PROCEDURE(glProgramUniform2ui64vARB);
DEFINE_PROCEDURE(glProgramUniform3i64ARB);
DEFINE_PROCEDURE(glProgramUniform3i64vARB);
DEFINE_PROCEDURE(glProgramUniform3ui64ARB);
DEFINE_PROCEDURE(glProgramUniform3ui64vARB);
DEFINE_PROCEDURE(glProgramUniform4i64ARB);
DEFINE_PROCEDURE(glProgramUniform4i64vARB);
DEFINE_PROCEDURE(glProgramUniform4ui64ARB);
DEFINE_PROCEDURE(glProgramUniform4ui64vARB);
