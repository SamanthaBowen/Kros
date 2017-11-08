#include "ProgramRef.hpp"

#include <iostream>
#include "Originals/gl_core/Program.hpp"

using namespace std;
using namespace glm;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

static_assert(sizeof(mat2) == (2 * 2 * sizeof(float)), "glm has unreliable padding.");
static_assert(sizeof(mat3) == (3 * 3 * sizeof(float)), "glm has unreliable padding.");
static_assert(sizeof(mat4) == (4 * 4 * sizeof(float)), "glm has unreliable padding.");

void ProgramRef::GetParameter(GLenum pname, GLint &param)
{
	switch (pname)
	{
		default:
			Originals::gl_core::GetProgramiv(Id, pname, &param);
			break;
	}
}

void ProgramRef::GetParameter(GLenum pname, GLint (&param)[])
{
	switch (pname)
	{
		default:
			Originals::gl_core::GetProgramiv(Id, pname, &param[0]);
			break;
	}
}

void ProgramRef::GetAttachedShaders(GLsizei maxCount, GLsizei *count, GLuint *shaders)
{
	Originals::gl_core::GetAttachedShaders(Id, maxCount, count, shaders);
}

void ProgramRef::AttachShader(ShaderRef shader)
{
	Originals::gl_core::AttachShader(Id, shader.Id);
}

void ProgramRef::DetachShader(ShaderRef shader)
{
	Originals::gl_core::DetachShader(Id, shader.Id);
}

void ProgramRef::Link()
{
	Originals::gl_core::LinkProgram(Id);
}

void ProgramRef::Validate()
{
	Originals::gl_core::ValidateProgram(Id);
}

void ProgramRef::GetInfoLog(GLsizei maxLength, GLsizei *length, GLchar *infoLog)
{
	// TODO: Custom Implementation

	Originals::gl_core::GetProgramInfoLog(Id, maxLength, length, infoLog);
}

GLint ProgramRef::GetAttributeLocation(const GLchar *name)
{
	return Originals::gl_core::GetAttribLocation(Id, name);
}

void ProgramRef::BindAttributeLocation(GLuint index, const GLchar *name)
{
	Originals::gl_core::BindAttribLocation(Id, index, name);
}

GLint ProgramRef::GetUniformLocation(const GLchar *name)
{
	return Originals::gl_core::GetUniformLocation(Id, name);
}

void ProgramRef::GetActiveUniform(GLuint index, GLsizei bufSize, GLsizei *length, GLint *size, GLenum *type, GLchar *name)
{
	Originals::gl_core::GetActiveUniform(Id, index, bufSize, length, size, type, name);
}

void ProgramRef::SetFragmentDataLocation(GLuint colorNumber, const char *name)
{
	Originals::gl_core::BindFragDataLocation(Id, colorNumber, name);
}

void ProgramRef::SetFragmentDataLocation(GLuint colorNumber, GLuint index, const char *name)
{
	Originals::gl_core::BindFragDataLocationIndexed(Id, colorNumber, index, name);
}

void ProgramRef::SetTransformFeedbackVaryings(Utils::array_view<const GLchar *> varyings, GLenum bufferMode)
{
	Originals::gl_core::TransformFeedbackVaryings(Id, varyings.size(), varyings.data(), bufferMode);
}

void ProgramRef::GetUniform(GLint location, GLfloat *values)
{
	Originals::gl_core::GetUniformfv(Id, location, values);
}

void ProgramRef::GetUniform(GLint location, GLint *values)
{
	Originals::gl_core::GetUniformiv(Id, location, values);
}

void ProgramRef::GetUniform(GLint location, GLuint *values)
{
	Originals::gl_core::GetUniformuiv(Id, location, values);
}

void ProgramRef::GetUniform(GLint location, GLdouble *values)
{
	Originals::gl_core::GetUniformdv(Id, location, values);
}

void ProgramRef::SetUniform(GLint location, GLfloat value)
{
	Originals::gl_core::ProgramUniform1f(Id, location, value);
}

void ProgramRef::SetUniform(GLint location, GLint value)
{
	Originals::gl_core::ProgramUniform1i(Id, location, value);
}

void ProgramRef::SetUniform(GLint location, GLuint value)
{
	Originals::gl_core::ProgramUniform1ui(Id, location, value);
}

void ProgramRef::SetUniform(GLint location, const mat2 &values, bool transposed)
{
	Originals::gl_core::ProgramUniformMatrix2fv(Id, location, 1, transposed ? GL_TRUE : GL_FALSE, &values[0][0]);
}

void ProgramRef::SetUniform(GLint location, const mat3 &values, bool transposed)
{
	Originals::gl_core::ProgramUniformMatrix3fv(Id, location, 1, transposed ? GL_TRUE : GL_FALSE, &values[0][0]);
}

void ProgramRef::SetUniform(GLint location, const mat4 &values, bool transposed)
{
	Originals::gl_core::ProgramUniformMatrix4fv(Id, location, 1, transposed ? GL_TRUE : GL_FALSE, &values[0][0]);
}

void ProgramRef::SetUniform(GLint location, const GLfloat *values, size_t count)
{
	Originals::gl_core::ProgramUniform1fv(Id, location, count, values);
}

void ProgramRef::SetUniform(GLint location, const GLint *values, size_t count)
{
	Originals::gl_core::ProgramUniform1iv(Id, location, count, values);
}

void ProgramRef::SetUniform(GLint location, const GLuint *values, size_t count)
{
	Originals::gl_core::ProgramUniform1uiv(Id, location, count, values);
}

void ProgramRef::SetUniform(GLint location, const array<GLfloat, 2> *values, size_t count)
{
	Originals::gl_core::ProgramUniform2fv(Id, location, count, &values[0][0]);
}

void ProgramRef::SetUniform(GLint location, const array<GLint, 2> *values, size_t count)
{
	Originals::gl_core::ProgramUniform2iv(Id, location, count, &values[0][0]);
}

void ProgramRef::SetUniform(GLint location, const array<GLuint, 2> *values, size_t count)
{
	Originals::gl_core::ProgramUniform2uiv(Id, location, count, &values[0][0]);
}

void ProgramRef::SetUniform(GLint location, const array<GLfloat, 3> *values, size_t count)
{
	Originals::gl_core::ProgramUniform3fv(Id, location, count, &values[0][0]);
}

void ProgramRef::SetUniform(GLint location, const array<GLint, 3> *values, size_t count)
{
	Originals::gl_core::ProgramUniform3iv(Id, location, count, &values[0][0]);
}

void ProgramRef::SetUniform(GLint location, const array<GLuint, 3> *values, size_t count)
{
	Originals::gl_core::ProgramUniform3uiv(Id, location, count, &values[0][0]);
}

void ProgramRef::SetUniform(GLint location, const array<GLfloat, 4> *values, size_t count)
{
	Originals::gl_core::ProgramUniform4fv(Id, location, count, &values[0][0]);
}

void ProgramRef::SetUniform(GLint location, const array<GLint, 4> *values, size_t count)
{
	Originals::gl_core::ProgramUniform4iv(Id, location, count, &values[0][0]);
}

void ProgramRef::SetUniform(GLint location, const array<GLuint, 4> *values, size_t count)
{
	Originals::gl_core::ProgramUniform4uiv(Id, location, count, &values[0][0]);
}

void ProgramRef::SetUniform(GLint location, const mat2 *values, size_t count, bool transposed)
{
	Originals::gl_core::ProgramUniformMatrix2fv(Id, location, count, transposed ? GL_TRUE : GL_FALSE, &values[0][0][0]);
}

void ProgramRef::SetUniform(GLint location, const mat3 *values, size_t count, bool transposed)
{
	Originals::gl_core::ProgramUniformMatrix3fv(Id, location, count, transposed ? GL_TRUE : GL_FALSE, &values[0][0][0]);
}

void ProgramRef::SetUniform(GLint location, const mat4 *values, size_t count, bool transposed)
{
	Originals::gl_core::ProgramUniformMatrix4fv(Id, location, count, transposed ? GL_TRUE : GL_FALSE, &values[0][0][0]);
}
