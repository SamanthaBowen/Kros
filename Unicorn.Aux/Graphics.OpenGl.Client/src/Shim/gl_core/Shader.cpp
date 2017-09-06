#include <iostream>

#include "Originals/gl_core.hpp"
#include <GL/gl.h>

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

extern "C"
{
	GLuint glCreateShader(GLenum shaderType)
	{
		return Originals::gl_core::CreateShader(shaderType);
	}

	void glDeleteShader(GLuint shader)
	{
		return Originals::gl_core::DeleteShader(shader);
	}

	void glShaderSource(GLuint shader, GLsizei count, const GLchar *const *string, const GLint *length)
	{
		return Originals::gl_core::ShaderSource(shader, count, string, length);
	}

	void glCompileShader(GLuint shader)
	{
		return Originals::gl_core::CompileShader(shader);
	}

	void glGetShaderiv(GLuint shader, GLenum pname, GLint *params)
	{
		return Originals::gl_core::GetShaderiv(shader, pname, params);
	}
}
