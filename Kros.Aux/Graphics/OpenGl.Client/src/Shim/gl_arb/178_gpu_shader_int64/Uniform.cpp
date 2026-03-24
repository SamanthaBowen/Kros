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

inline static auto GetCurrentProgram()
{
	return Context::GetCurrent()->GetShaderLayer()->GetCurrentProgram();
}

extern "C"
{
	void glUniform1i64ARB(GLint location, GLint64 v0)
	{
		GetCurrentProgram().SetUniform(location, v0);
	}

	void glUniform1ui64ARB(GLint location, GLuint64 v0)
	{
		GetCurrentProgram().SetUniform(location, v0);
	}

	void glUniform2i64ARB(GLint location, GLint64 v0, GLint64 v1)
	{
		GetCurrentProgram().SetUniform(location, {v0, v1});
	}

	void glUniform2ui64ARB(GLint location, GLuint64 v0, GLuint64 v1)
	{
		GetCurrentProgram().SetUniform(location, {v0, v1});
	}

	void glUniform3i64ARB(GLint location, GLint64 v0, GLint64 v1, GLint64 v2)
	{
		GetCurrentProgram().SetUniform(location, {v0, v1, v2});
	}

	void glUniform3ui64ARB(GLint location, GLuint64 v0, GLuint64 v1, GLuint64 v2)
	{
		GetCurrentProgram().SetUniform(location, {v0, v1, v2});
	}

	void glUniform4i64ARB(GLint location, GLint64 v0, GLint64 v1, GLint64 v2, GLint64 v3)
	{
		GetCurrentProgram().SetUniform(location, {v0, v1, v2, v3});
	}

	void glUniform4ui64ARB(GLint location, GLuint64 v0, GLuint64 v1, GLuint64 v2, GLuint64 v3)
	{
		GetCurrentProgram().SetUniform(location, {v0, v1, v2, v3});
	}

	void glUniform1i64vARB(GLint location, GLsizei count, const GLint64 *value)
	{
		GetCurrentProgram().SetUniform(location, value, count);
	}

	void glUniform1ui64vARB(GLint location, GLsizei count, const GLuint64 *value)
	{
		GetCurrentProgram().SetUniform(location, value, count);
	}

	void glUniform2i64vARB(GLint location, GLsizei count, const GLint64 *value)
	{
		GetCurrentProgram().SetUniform(location, &as_array<2>(value), count);
	}

	void glUniform2ui64vARB(GLint location, GLsizei count, const GLuint64 *value)
	{
		GetCurrentProgram().SetUniform(location, &as_array<2>(value), count);
	}

	void glUniform3i64vARB(GLint location, GLsizei count, const GLint64 *value)
	{
		GetCurrentProgram().SetUniform(location, &as_array<3>(value), count);
	}

	void glUniform3ui64vARB(GLint location, GLsizei count, const GLuint64 *value)
	{
		GetCurrentProgram().SetUniform(location, &as_array<3>(value), count);
	}

	void glUniform4i64vARB(GLint location, GLsizei count, const GLint64 *value)
	{
		GetCurrentProgram().SetUniform(location, &as_array<4>(value), count);
	}

	void glUniform4ui64vARB(GLint location, GLsizei count, const GLuint64 *value)
	{
		GetCurrentProgram().SetUniform(location, &as_array<4>(value), count);
	}
}

#define DEFINE_PROCEDURE(name) static Kros::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glUniform1i64ARB);
DEFINE_PROCEDURE(glUniform1i64vARB);
DEFINE_PROCEDURE(glUniform1ui64ARB);
DEFINE_PROCEDURE(glUniform1ui64vARB);
DEFINE_PROCEDURE(glUniform2i64ARB);
DEFINE_PROCEDURE(glUniform2i64vARB);
DEFINE_PROCEDURE(glUniform2ui64ARB);
DEFINE_PROCEDURE(glUniform2ui64vARB);
DEFINE_PROCEDURE(glUniform3i64ARB);
DEFINE_PROCEDURE(glUniform3i64vARB);
DEFINE_PROCEDURE(glUniform3ui64ARB);
DEFINE_PROCEDURE(glUniform3ui64vARB);
DEFINE_PROCEDURE(glUniform4i64ARB);
DEFINE_PROCEDURE(glUniform4i64vARB);
DEFINE_PROCEDURE(glUniform4ui64ARB);
DEFINE_PROCEDURE(glUniform4ui64vARB);
