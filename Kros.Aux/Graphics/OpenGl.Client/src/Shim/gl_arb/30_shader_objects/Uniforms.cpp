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

#include "Implementation/Context.hpp"
#include "Implementation/ProcedureMap.hpp"

#define GL_GLEXT_PROTOTYPES
#include <GL/glext.h>

#include <Shim/gl_arb/30_shader_objects/ArbObjectManager.hpp>
#include <Shim/gl_arb/30_shader_objects/ArbObjectRef.hpp>

using namespace Kros::Aux::Graphics::OpenGl::detail;

extern "C"
{
	void glUniform1fARB(GLint location, GLfloat v0)
	{
		glUniform1f(location, v0);
	}

	void glUniform2fARB(GLint location, GLfloat v0, GLfloat v1)
	{
		glUniform2f(location, v0, v1);
	}

	void glUniform3fARB(GLint location, GLfloat v0, GLfloat v1, GLfloat v2)
	{
		glUniform3f(location, v0, v1, v2);
	}

	void glUniform4fARB(GLint location, GLfloat v0, GLfloat v1, GLfloat v2, GLfloat v3)
	{
		glUniform4f(location, v0, v1, v2, v3);
	}

	void glUniform1iARB(GLint location, GLint v0)
	{
		glUniform1i(location, v0);
	}

	void glUniform2iARB(GLint location, GLint v0, GLint v1)
	{
		glUniform2i(location, v0, v1);
	}

	void glUniform3iARB(GLint location, GLint v0, GLint v1, GLint v2)
	{
		glUniform3i(location, v0, v1, v2);
	}

	void glUniform4iARB(GLint location, GLint v0, GLint v1, GLint v2, GLint v3)
	{
		glUniform4i(location, v0, v1, v2, v3);
	}

	void glUniform1fvARB(GLint location, GLsizei count, const GLfloat *value)
	{
		glUniform1fv(location, count, value);
	}

	void glUniform2fvARB(GLint location, GLsizei count, const GLfloat *value)
	{
		glUniform2fv(location, count, value);
	}

	void glUniform3fvARB(GLint location, GLsizei count, const GLfloat *value)
	{
		glUniform3fv(location, count, value);
	}

	void glUniform4fvARB(GLint location, GLsizei count, const GLfloat *value)
	{
		glUniform4fv(location, count, value);
	}

	void glUniform1ivARB(GLint location, GLsizei count, const GLint *value)
	{
		glUniform1iv(location, count, value);
	}

	void glUniform2ivARB(GLint location, GLsizei count, const GLint *value)
	{
		glUniform2iv(location, count, value);
	}

	void glUniform3ivARB(GLint location, GLsizei count, const GLint *value)
	{
		glUniform3iv(location, count, value);
	}

	void glUniform4ivARB(GLint location, GLsizei count, const GLint *value)
	{
		glUniform4iv(location, count, value);
	}

	void glUniformMatrix2fvARB(GLint location, GLsizei count, GLboolean transpose, const GLfloat *value)
	{
		glUniformMatrix2fv(location, count, transpose, value);
	}

	void glUniformMatrix3fvARB(GLint location, GLsizei count, GLboolean transpose, const GLfloat *value)
	{
		glUniformMatrix3fv(location, count, transpose, value);
	}

	void glUniformMatrix4fvARB(GLint location, GLsizei count, GLboolean transpose, const GLfloat *value)
	{
		glUniformMatrix4fv(location, count, transpose, value);
	}

	GLint glGetUniformLocationARB(GLuint programObj, const GLchar *name)
	{
		return ArbObjectManager::Instance.GetObject(programObj).AsProgram().GetUniformLocation(name);
	}

	void glGetActiveUniformARB(GLuint programObj, GLuint index, GLsizei maxLength, GLsizei *length, GLint *size, GLenum *type, GLchar *name)
	{
		ArbObjectManager::Instance.GetObject(programObj).AsProgram().GetActiveUniform(index, maxLength, length, size, type, name);
	}

	void glGetUniformfvARB(GLuint programObj, int location, float *params)
	{
		ArbObjectManager::Instance.GetObject(programObj).AsProgram().GetUniform(location, params);
	}

	void glGetUniformivARB(GLuint programObj, int location, int *params)
	{
		ArbObjectManager::Instance.GetObject(programObj).AsProgram().GetUniform(location, params);
	}
}

#define DEFINE_PROCEDURE(name) static Kros::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glUniform1fARB);
DEFINE_PROCEDURE(glUniform2fARB);
DEFINE_PROCEDURE(glUniform3fARB);
DEFINE_PROCEDURE(glUniform4fARB);

DEFINE_PROCEDURE(glUniform1iARB);
DEFINE_PROCEDURE(glUniform2iARB);
DEFINE_PROCEDURE(glUniform3iARB);
DEFINE_PROCEDURE(glUniform4iARB);

DEFINE_PROCEDURE(glUniform1fvARB);
DEFINE_PROCEDURE(glUniform2fvARB);
DEFINE_PROCEDURE(glUniform3fvARB);
DEFINE_PROCEDURE(glUniform4fvARB);

DEFINE_PROCEDURE(glUniform1ivARB);
DEFINE_PROCEDURE(glUniform2ivARB);
DEFINE_PROCEDURE(glUniform3ivARB);
DEFINE_PROCEDURE(glUniform4ivARB);

DEFINE_PROCEDURE(glUniformMatrix2fvARB);
DEFINE_PROCEDURE(glUniformMatrix3fvARB);
DEFINE_PROCEDURE(glUniformMatrix4fvARB);

DEFINE_PROCEDURE(glGetUniformLocationARB);
DEFINE_PROCEDURE(glGetActiveUniformARB);
DEFINE_PROCEDURE(glGetUniformfvARB);
DEFINE_PROCEDURE(glGetUniformivARB);
