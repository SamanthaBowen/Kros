#include <iostream>

#include "Implementation/Context.hpp"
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
		Originals::gl_core::DeleteShader(shader);
	}

	void glGetShaderiv(GLuint shader, GLenum pname, GLint *params)
	{
		Context::CurrentContext->GetShaderLayer()->GetShader(shader).GetParameter(pname, *reinterpret_cast<GLint(*)[]>(params));
	}

	void glGetShaderSource(GLuint shader, GLsizei bufSize, GLsizei *length, GLchar *source)
	{
		Context::CurrentContext->GetShaderLayer()->GetShader(shader).GetSource(bufSize, length, source);
	}

	void glShaderSource(GLuint shader, GLsizei count, const GLchar *const *string, const GLint *length)
	{
		Context::CurrentContext->GetShaderLayer()->GetShader(shader).SetSource(count, string, length);
	}

	void glCompileShader(GLuint shader)
	{
		Context::CurrentContext->GetShaderLayer()->GetShader(shader).Compile();
	}

	// TODO: glShaderBinary
}
