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
using namespace Kros::Utils;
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

static inline auto GetShader(GLuint shader)
{
	return GetShaderLayer()->GetShader(shader);
}

extern "C"
{
	void glBindFragDataLocation(GLuint program, GLuint colorNumber, const char *name)
	{
		GetProgram(program).SetFragmentDataLocation(colorNumber, name);
	}

	void glBindFragDataLocationIndexed(GLuint program, GLuint colorNumber, GLuint index, const char *name)
	{
		GetProgram(program).SetFragmentDataLocation(colorNumber, index, name);
	}

	GLuint glCreateProgram()
	{
		return GetShaderLayer()->CreateProgram().Id;
	}

	void glDeleteProgram(GLuint program)
	{
		GetShaderLayer()->DeleteProgram(GetProgram(program));
	}

	void glGetProgramiv(GLuint program, GLenum pname, GLint *params)
	{
		GetProgram(program).GetParameter(pname, as_array(params));
	}

	void glGetProgramInfoLog(GLuint program, GLsizei maxLength, GLsizei *length, GLchar *infoLog)
	{
		GetProgram(program).GetInfoLog(maxLength, length, infoLog);
	}

	void glGetActiveUniform(GLuint program, GLuint index, GLsizei bufSize, GLsizei *length, GLint *size, GLenum *type, GLchar *name)
	{
		GetProgram(program).GetActiveUniform(index, bufSize, length, size, type, name);
	}

	void glGetAttachedShaders(GLuint program, GLsizei maxCount, GLsizei *count, GLuint *shaders)
	{
		GetProgram(program).GetAttachedShaders(maxCount, count, shaders);
	}

	void glGetUniformfv(GLuint program, GLint location, GLfloat *params)
	{
		GetProgram(program).GetUniform(location, params);
	}

	void glGetUniformiv(GLuint program, GLint location, GLint *params)
	{
		GetProgram(program).GetUniform(location, params);
	}

	void glGetUniformuiv(GLuint program, GLint location, GLuint *params)
	{
		GetProgram(program).GetUniform(location, params);
	}

	void glGetUniformdv(GLuint program, GLint location, GLdouble *params)
	{
		GetProgram(program).GetUniform(location, params);
	}

	void glGetnUniformfv(GLuint program, GLint location, GLsizei bufSize, GLfloat *params)
	{
		GetProgram(program).GetUniform(location, bufSize, params);
	}

	void glGetnUniformiv(GLuint program, GLint location, GLsizei bufSize, GLint *params)
	{
		GetProgram(program).GetUniform(location, bufSize, params);
	}

	void glGetnUniformuiv(GLuint program, GLint location, GLsizei bufSize, GLuint *params)
	{
		GetProgram(program).GetUniform(location, bufSize, params);
	}

	void glGetnUniformdv(GLuint program, GLint location, GLsizei bufSize, GLdouble *params)
	{
		GetProgram(program).GetUniform(location, bufSize, params);
	}

	GLint glGetUniformLocation(GLuint program, const GLchar *name)
	{
		return GetProgram(program).GetUniformLocation(name);
	}

	void glAttachShader(GLuint program, GLuint shader)
	{
		GetProgram(program).AttachShader(GetShader(shader));
	}

	void glDetachShader(GLuint program, GLuint shader)
	{
		GetProgram(program).DetachShader(GetShader(shader));
	}

	GLint glGetAttribLocation(GLuint program, const GLchar *name)
	{
		return GetProgram(program).GetAttributeLocation(name);
	}

	void glBindAttribLocation(GLuint program, GLuint index, const GLchar *name)
	{
		GetProgram(program).BindAttributeLocation(index, name);
	}

	void glLinkProgram(GLuint program)
	{
		GetProgram(program).Link();
	}

	void glProgramParameteri(GLuint program, GLenum pname, GLint value)
	{
		GetProgram(program).SetParameter(pname, value);
	}

	void glUseProgram(GLuint program)
	{
		GetShaderLayer()->UseProgram(GetProgram(program));
	}

	void glValidateProgram(GLuint program)
	{
		GetProgram(program).Validate();
	}

	// TODO: glProgramBinary

	void glTransformFeedbackVaryings(GLuint program, GLsizei count, const char *const *varyings, GLenum bufferMode)
	{
		GetProgram(program).SetTransformFeedbackVaryings(array_view(varyings, count), bufferMode);
	}
}

#define DEFINE_PROCEDURE(name) static Kros::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glBindFragDataLocation);
DEFINE_PROCEDURE(glBindFragDataLocationIndexed);
DEFINE_PROCEDURE(glCreateProgram);
DEFINE_PROCEDURE(glDeleteProgram);
DEFINE_PROCEDURE(glGetProgramiv);
DEFINE_PROCEDURE(glGetProgramInfoLog);
DEFINE_PROCEDURE(glGetActiveUniform);
DEFINE_PROCEDURE(glGetAttachedShaders);
DEFINE_PROCEDURE(glGetUniformfv);
DEFINE_PROCEDURE(glGetUniformiv);
DEFINE_PROCEDURE(glGetUniformuiv);
DEFINE_PROCEDURE(glGetUniformdv);
DEFINE_PROCEDURE(glGetnUniformfv);
DEFINE_PROCEDURE(glGetnUniformiv);
DEFINE_PROCEDURE(glGetnUniformuiv);
DEFINE_PROCEDURE(glGetnUniformdv);
DEFINE_PROCEDURE(glGetUniformLocation);
DEFINE_PROCEDURE(glAttachShader);
DEFINE_PROCEDURE(glDetachShader);
DEFINE_PROCEDURE(glGetAttribLocation);
DEFINE_PROCEDURE(glBindAttribLocation);
DEFINE_PROCEDURE(glLinkProgram);
DEFINE_PROCEDURE(glProgramParameteri);
DEFINE_PROCEDURE(glUseProgram);
DEFINE_PROCEDURE(glTransformFeedbackVaryings);
