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

#include <iostream>
#include "Originals/gl_core/Program.hpp"
#include "Originals/gl_arb/178_gpu_shader_int64.hpp"

using namespace std;
using namespace glm;

using namespace Kros::Aux::Graphics::OpenGl;
using namespace Kros::Aux::Graphics::OpenGl::detail;

static_assert(sizeof(mat2) == (2 * 2 * sizeof(float)), "glm has unreliable padding.");
static_assert(sizeof(mat3) == (3 * 3 * sizeof(float)), "glm has unreliable padding.");
static_assert(sizeof(mat4) == (4 * 4 * sizeof(float)), "glm has unreliable padding.");

void Program::GetParameter(GLenum pname, GLint &param)
{
	switch (pname)
	{
		default:
			Originals::gl_core::GetProgramiv(Id, pname, &param);
			break;
	}
}

void Program::GetParameter(GLenum pname, GLint (&param)[])
{
	switch (pname)
	{
		default:
			Originals::gl_core::GetProgramiv(Id, pname, &param[0]);
			break;
	}
}

void Program::SetParameter(GLenum pname, GLint value)
{
	switch (pname)
	{
		default:
			Originals::gl_core::ProgramParameteri(Id, pname, value);
	}
}

void Program::GetAttachedShaders(GLsizei maxCount, GLsizei *count, GLuint *shaders)
{
	Originals::gl_core::GetAttachedShaders(Id, maxCount, count, shaders);
}

void Program::AttachShader(Shader shader)
{
	Originals::gl_core::AttachShader(Id, shader.Id);
}

void Program::DetachShader(Shader shader)
{
	Originals::gl_core::DetachShader(Id, shader.Id);
}

void Program::Link()
{
	Originals::gl_core::LinkProgram(Id);
}

void Program::Validate()
{
	Originals::gl_core::ValidateProgram(Id);
}

void Program::GetInfoLog(GLsizei maxLength, GLsizei *length, GLchar *infoLog)
{
	// TODO: Custom Implementation

	Originals::gl_core::GetProgramInfoLog(Id, maxLength, length, infoLog);
}

GLint Program::GetAttributeLocation(const GLchar *name)
{
	return Originals::gl_core::GetAttribLocation(Id, name);
}

void Program::BindAttributeLocation(GLuint index, const GLchar *name)
{
	Originals::gl_core::BindAttribLocation(Id, index, name);
}

GLint Program::GetUniformLocation(const GLchar *name)
{
	return Originals::gl_core::GetUniformLocation(Id, name);
}

void Program::GetActiveUniform(GLuint index, GLsizei bufSize, GLsizei *length, GLint *size, GLenum *type, GLchar *name)
{
	Originals::gl_core::GetActiveUniform(Id, index, bufSize, length, size, type, name);
}

void Program::SetFragmentDataLocation(GLuint colorNumber, const char *name)
{
	Originals::gl_core::BindFragDataLocation(Id, colorNumber, name);
}

void Program::SetFragmentDataLocation(GLuint colorNumber, GLuint index, const char *name)
{
	Originals::gl_core::BindFragDataLocationIndexed(Id, colorNumber, index, name);
}

void Program::SetTransformFeedbackVaryings(Utils::array_view<const GLchar *> varyings, GLenum bufferMode)
{
	Originals::gl_core::TransformFeedbackVaryings(Id, varyings.size(), varyings.data(), bufferMode);
}

void Program::GetUniform(GLint location, GLfloat *values)
{
	Originals::gl_core::GetUniformfv(Id, location, values);
}

void Program::GetUniform(GLint location, GLint *values)
{
	Originals::gl_core::GetUniformiv(Id, location, values);
}

void Program::GetUniform(GLint location, GLuint *values)
{
	Originals::gl_core::GetUniformuiv(Id, location, values);
}

void Program::GetUniform(GLint location, GLdouble *values)
{
	Originals::gl_core::GetUniformdv(Id, location, values);
}

void Program::GetUniform(GLint location, GLint64 *values)
{
	Originals::gl_arb_178::GetUniformi64v(Id, location, values);
}

void Program::GetUniform(GLint location, GLuint64 *values)
{
	Originals::gl_arb_178::GetUniformui64v(Id, location, values);
}

void Program::GetUniform(GLint location, GLsizei bufSize, GLfloat *values)
{
	Originals::gl_core::GetnUniformfv(Id, location, bufSize, values);
}

void Program::GetUniform(GLint location, GLsizei bufSize, GLint *values)
{
	Originals::gl_core::GetnUniformiv(Id, location, bufSize, values);
}

void Program::GetUniform(GLint location, GLsizei bufSize, GLuint *values)
{
	Originals::gl_core::GetnUniformuiv(Id, location, bufSize, values);
}

void Program::GetUniform(GLint location, GLsizei bufSize, GLdouble *values)
{
	Originals::gl_core::GetnUniformdv(Id, location, bufSize, values);
}

void Program::GetUniform(GLint location, GLsizei bufSize, GLint64 *values)
{
	Originals::gl_arb_178::GetnUniformi64v(Id, location, bufSize, values);
}

void Program::GetUniform(GLint location, GLsizei bufSize, GLuint64 *values)
{
	Originals::gl_arb_178::GetnUniformui64v(Id, location, bufSize, values);
}

void Program::SetUniform(GLint location, GLfloat value)
{
	Originals::gl_core::ProgramUniform1f(Id, location, value);
}

void Program::SetUniform(GLint location, GLint value)
{
	Originals::gl_core::ProgramUniform1i(Id, location, value);
}

void Program::SetUniform(GLint location, GLuint value)
{
	Originals::gl_core::ProgramUniform1ui(Id, location, value);
}

void Program::SetUniform(GLint location, GLint64 value)
{
	Originals::gl_arb_178::ProgramUniform1i64(Id, location, value);
}

void Program::SetUniform(GLint location, GLuint64 value)
{
	Originals::gl_arb_178::ProgramUniform1ui64(Id, location, value);
}

void Program::SetUniform(GLint location, const mat2 &values, bool transposed)
{
	Originals::gl_core::ProgramUniformMatrix2fv(Id, location, 1, transposed ? GL_TRUE : GL_FALSE, &values[0][0]);
}

void Program::SetUniform(GLint location, const mat3 &values, bool transposed)
{
	Originals::gl_core::ProgramUniformMatrix3fv(Id, location, 1, transposed ? GL_TRUE : GL_FALSE, &values[0][0]);
}

void Program::SetUniform(GLint location, const mat4 &values, bool transposed)
{
	Originals::gl_core::ProgramUniformMatrix4fv(Id, location, 1, transposed ? GL_TRUE : GL_FALSE, &values[0][0]);
}

void Program::SetUniform(GLint location, const GLfloat *values, size_t count)
{
	Originals::gl_core::ProgramUniform1fv(Id, location, count, values);
}

void Program::SetUniform(GLint location, const GLint *values, size_t count)
{
	Originals::gl_core::ProgramUniform1iv(Id, location, count, values);
}

void Program::SetUniform(GLint location, const GLuint *values, size_t count)
{
	Originals::gl_core::ProgramUniform1uiv(Id, location, count, values);
}

void Program::SetUniform(GLint location, const GLint64 *values, size_t count)
{
	Originals::gl_arb_178::ProgramUniform1i64v(Id, location, count, values);
}

void Program::SetUniform(GLint location, const GLuint64 *values, size_t count)
{
	Originals::gl_arb_178::ProgramUniform1ui64v(Id, location, count, values);
}

void Program::SetUniform(GLint location, const array<GLfloat, 2> *values, size_t count)
{
	Originals::gl_core::ProgramUniform2fv(Id, location, count, &values[0][0]);
}

void Program::SetUniform(GLint location, const array<GLint, 2> *values, size_t count)
{
	Originals::gl_core::ProgramUniform2iv(Id, location, count, &values[0][0]);
}

void Program::SetUniform(GLint location, const array<GLuint, 2> *values, size_t count)
{
	Originals::gl_core::ProgramUniform2uiv(Id, location, count, &values[0][0]);
}

void Program::SetUniform(GLint location, const array<GLint64, 2> *values, size_t count)
{
	Originals::gl_arb_178::ProgramUniform2i64v(Id, location, count, &values[0][0]);
}

void Program::SetUniform(GLint location, const array<GLuint64, 2> *values, size_t count)
{
	Originals::gl_arb_178::ProgramUniform2ui64v(Id, location, count, &values[0][0]);
}

void Program::SetUniform(GLint location, const array<GLfloat, 3> *values, size_t count)
{
	Originals::gl_core::ProgramUniform3fv(Id, location, count, &values[0][0]);
}

void Program::SetUniform(GLint location, const array<GLint, 3> *values, size_t count)
{
	Originals::gl_core::ProgramUniform3iv(Id, location, count, &values[0][0]);
}

void Program::SetUniform(GLint location, const array<GLuint, 3> *values, size_t count)
{
	Originals::gl_core::ProgramUniform3uiv(Id, location, count, &values[0][0]);
}

void Program::SetUniform(GLint location, const array<GLint64, 3> *values, size_t count)
{
	Originals::gl_arb_178::ProgramUniform3i64v(Id, location, count, &values[0][0]);
}

void Program::SetUniform(GLint location, const array<GLuint64, 3> *values, size_t count)
{
	Originals::gl_arb_178::ProgramUniform3ui64v(Id, location, count, &values[0][0]);
}

void Program::SetUniform(GLint location, const array<GLfloat, 4> *values, size_t count)
{
	Originals::gl_core::ProgramUniform4fv(Id, location, count, &values[0][0]);
}

void Program::SetUniform(GLint location, const array<GLint, 4> *values, size_t count)
{
	Originals::gl_core::ProgramUniform4iv(Id, location, count, &values[0][0]);
}

void Program::SetUniform(GLint location, const array<GLuint, 4> *values, size_t count)
{
	Originals::gl_core::ProgramUniform4uiv(Id, location, count, &values[0][0]);
}

void Program::SetUniform(GLint location, const array<GLint64, 4> *values, size_t count)
{
	Originals::gl_arb_178::ProgramUniform4i64v(Id, location, count, &values[0][0]);
}

void Program::SetUniform(GLint location, const array<GLuint64, 4> *values, size_t count)
{
	Originals::gl_arb_178::ProgramUniform4ui64v(Id, location, count, &values[0][0]);
}

void Program::SetUniform(GLint location, const mat2 *values, size_t count, bool transposed)
{
	Originals::gl_core::ProgramUniformMatrix2fv(Id, location, count, transposed ? GL_TRUE : GL_FALSE, &values[0][0][0]);
}

void Program::SetUniform(GLint location, const mat3 *values, size_t count, bool transposed)
{
	Originals::gl_core::ProgramUniformMatrix3fv(Id, location, count, transposed ? GL_TRUE : GL_FALSE, &values[0][0][0]);
}

void Program::SetUniform(GLint location, const mat4 *values, size_t count, bool transposed)
{
	Originals::gl_core::ProgramUniformMatrix4fv(Id, location, count, transposed ? GL_TRUE : GL_FALSE, &values[0][0][0]);
}
