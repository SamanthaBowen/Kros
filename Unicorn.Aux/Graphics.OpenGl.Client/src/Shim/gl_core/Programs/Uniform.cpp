#include <iostream>

#include "Originals/gl_core.hpp"
#include <GL/gl.h>

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

extern "C"
{
	void glProgramUniform1f(GLuint program, GLint location, GLfloat v0)
	{
		return Originals::gl_core::ProgramUniform1f(program, location, v0);
	}

	void glProgramUniform2f(GLuint program, GLint location, GLfloat v0, GLfloat v1)
	{
		return Originals::gl_core::ProgramUniform2f(program, location, v0, v1);
	}

	void glProgramUniform3f(GLuint program, GLint location, GLfloat v0, GLfloat v1, GLfloat v2)
	{
		return Originals::gl_core::ProgramUniform3f(program, location, v0, v1, v2);
	}

	void glProgramUniform4f(GLuint program, GLint location, GLfloat v0, GLfloat v1, GLfloat v2, GLfloat v3)
	{
		return Originals::gl_core::ProgramUniform4f(program, location, v0, v1, v2, v3);
	}

	void glProgramUniform1i(GLuint program, GLint location, GLint v0)
	{
		return Originals::gl_core::ProgramUniform1i(program, location, v0);
	}

	void glProgramUniform2i(GLuint program, GLint location, GLint v0, GLint v1)
	{
		return Originals::gl_core::ProgramUniform2i(program, location, v0, v1);
	}

	void glProgramUniform3i(GLuint program, GLint location, GLint v0, GLint v1, GLint v2)
	{
		return Originals::gl_core::ProgramUniform3i(program, location, v0, v1, v2);
	}

	void glProgramUniform4i(GLuint program, GLint location, GLint v0, GLint v1, GLint v2, GLint v3)
	{
		return Originals::gl_core::ProgramUniform4i(program, location, v0, v1, v2, v3);
	}

	void glProgramUniform1ui(GLuint program, GLint location, GLuint v0)
	{
		return Originals::gl_core::ProgramUniform1ui(program, location, v0);
	}

	void glProgramUniform2ui(GLuint program, GLint location, GLuint v0, GLuint v1)
	{
		return Originals::gl_core::ProgramUniform2ui(program, location, v0, v1);
	}

	void glProgramUniform3ui(GLuint program, GLint location, GLuint v0, GLuint v1, GLuint v2)
	{
		return Originals::gl_core::ProgramUniform3ui(program, location, v0, v1, v2);
	}

	void glProgramUniform4ui(GLuint program, GLint location, GLuint v0, GLuint v1, GLuint v2, GLuint v3)
	{
		return Originals::gl_core::ProgramUniform4ui(program, location, v0, v1, v2, v3);
	}
}
