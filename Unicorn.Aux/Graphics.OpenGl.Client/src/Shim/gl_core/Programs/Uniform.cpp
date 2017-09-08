#include <iostream>

#include "Implementation/Context.hpp"
#include "Originals/gl_core.hpp"
#include <GL/gl.h>

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

template <typename T, size_t L>
using constarrayptr = const T(*)[L];

template <size_t L, typename T>
inline static constarrayptr<T, L> ArrayCast(const T *values)
{
	return reinterpret_cast<constarrayptr<T, L>>(values);
}

extern "C"
{
	void glProgramUniform1f(GLuint program, GLint location, GLfloat v0)
	{
		Context::CurrentContext->GetShaderLayer()->SetProgramUniform(program, location, v0);
	}

	void glProgramUniform2f(GLuint program, GLint location, GLfloat v0, GLfloat v1)
	{
		Context::CurrentContext->GetShaderLayer()->SetProgramUniform(program, location, {v0, v1});
	}

	void glProgramUniform3f(GLuint program, GLint location, GLfloat v0, GLfloat v1, GLfloat v2)
	{
		Context::CurrentContext->GetShaderLayer()->SetProgramUniform(program, location, {v0, v1, v2});
	}

	void glProgramUniform4f(GLuint program, GLint location, GLfloat v0, GLfloat v1, GLfloat v2, GLfloat v3)
	{
		Context::CurrentContext->GetShaderLayer()->SetProgramUniform(program, location, {v0, v1, v2, v3});
	}

	void glProgramUniform1i(GLuint program, GLint location, GLint v0)
	{
		Context::CurrentContext->GetShaderLayer()->SetProgramUniform(program, location, v0);
	}

	void glProgramUniform2i(GLuint program, GLint location, GLint v0, GLint v1)
	{
		Context::CurrentContext->GetShaderLayer()->SetProgramUniform(program, location, {v0, v1});
	}

	void glProgramUniform3i(GLuint program, GLint location, GLint v0, GLint v1, GLint v2)
	{
		Context::CurrentContext->GetShaderLayer()->SetProgramUniform(program, location, {v0, v1, v2});
	}

	void glProgramUniform4i(GLuint program, GLint location, GLint v0, GLint v1, GLint v2, GLint v3)
	{
		Context::CurrentContext->GetShaderLayer()->SetProgramUniform(program, location, {v0, v1, v2, v3});
	}

	void glProgramUniform1ui(GLuint program, GLint location, GLuint v0)
	{
		Context::CurrentContext->GetShaderLayer()->SetProgramUniform(program, location, v0);
	}

	void glProgramUniform2ui(GLuint program, GLint location, GLuint v0, GLuint v1)
	{
		Context::CurrentContext->GetShaderLayer()->SetProgramUniform(program, location, {v0, v1});
	}

	void glProgramUniform3ui(GLuint program, GLint location, GLuint v0, GLuint v1, GLuint v2)
	{
		Context::CurrentContext->GetShaderLayer()->SetProgramUniform(program, location, {v0, v1, v2});
	}

	void glProgramUniform4ui(GLuint program, GLint location, GLuint v0, GLuint v1, GLuint v2, GLuint v3)
	{
		Context::CurrentContext->GetShaderLayer()->SetProgramUniform(program, location, {v0, v1, v2, v3});
	}

	void glProgramUniform1fv(GLuint program, GLint location, GLsizei count, const GLfloat *value)
	{
		Context::CurrentContext->GetShaderLayer()->SetProgramUniform(program, location, value, count);
	}

	void glProgramUniform2fv(GLuint program, GLint location, GLsizei count, const GLfloat *value)
	{
		Context::CurrentContext->GetShaderLayer()->SetProgramUniform(program, location, ArrayCast<2>(value), count);
	}

	void glProgramUniform3fv(GLuint program, GLint location, GLsizei count, const GLfloat *value)
	{
		Context::CurrentContext->GetShaderLayer()->SetProgramUniform(program, location, ArrayCast<3>(value), count);
	}

	void glProgramUniform4fv(GLuint program, GLint location, GLsizei count, const GLfloat *value)
	{
		Context::CurrentContext->GetShaderLayer()->SetProgramUniform(program, location, ArrayCast<4>(value), count);
	}

	void glProgramUniform1iv(GLuint program, GLint location, GLsizei count, const GLint *value)
	{
		Context::CurrentContext->GetShaderLayer()->SetProgramUniform(program, location, value, count);
	}

	void glProgramUniform2iv(GLuint program, GLint location, GLsizei count, const GLint *value)
	{
		Context::CurrentContext->GetShaderLayer()->SetProgramUniform(program, location, ArrayCast<2>(value), count);
	}

	void glProgramUniform3iv(GLuint program, GLint location, GLsizei count, const GLint *value)
	{
		Context::CurrentContext->GetShaderLayer()->SetProgramUniform(program, location, ArrayCast<3>(value), count);
	}

	void glProgramUniform4iv(GLuint program, GLint location, GLsizei count, const GLint *value)
	{
		Context::CurrentContext->GetShaderLayer()->SetProgramUniform(program, location, ArrayCast<4>(value), count);
	}

	void glProgramUniform1uiv(GLuint program, GLint location, GLsizei count, const GLuint *value)
	{
		Context::CurrentContext->GetShaderLayer()->SetProgramUniform(program, location, value, count);
	}

	void glProgramUniform2uiv(GLuint program, GLint location, GLsizei count, const GLuint *value)
	{
		Context::CurrentContext->GetShaderLayer()->SetProgramUniform(program, location, ArrayCast<2>(value), count);
	}

	void glProgramUniform3uiv(GLuint program, GLint location, GLsizei count, const GLuint *value)
	{
		Context::CurrentContext->GetShaderLayer()->SetProgramUniform(program, location, ArrayCast<3>(value), count);
	}

	void glProgramUniform4uiv(GLuint program, GLint location, GLsizei count, const GLuint *value)
	{
		Context::CurrentContext->GetShaderLayer()->SetProgramUniform(program, location, ArrayCast<4>(value), count);
	}
}
