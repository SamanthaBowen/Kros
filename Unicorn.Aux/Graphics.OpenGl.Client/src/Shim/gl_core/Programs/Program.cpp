#include <iostream>

#include "Originals/gl_core.hpp"
#include <GL/gl.h>

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

extern "C"
{
	GLuint glCreateProgram()
	{
		cout << "Calling glCreateProgram." << endl;
		return Originals::gl_core::CreateProgram();
	}

	void glAttachShader(GLuint program, GLuint shader)
	{
		cout << "Calling glAttachShader." << endl;
		return Originals::gl_core::AttachShader(program, shader);
	}

	void glDetachShader(GLuint program, GLuint shader)
	{
		cout << "Calling glDetachShader." << endl;
		return Originals::gl_core::DetachShader(program, shader);
	}

	void glBindAttribLocation(GLuint program, GLuint index, const GLchar *name)
	{
		cout << "Calling glBindAttribLocation." << endl;
		return Originals::gl_core::BindAttribLocation(program, index, name);
	}

	void glLinkProgram(GLuint program)
	{
		cout << "Calling glLinkProgram." << endl;
		return Originals::gl_core::LinkProgram(program);
	}

	void glGetProgramiv(GLuint program, GLenum pname, GLint *params)
	{
		cout << "Calling glGetProgramiv." << endl;
		return Originals::gl_core::GetProgramiv(program, pname, params);
	}

	void glUseProgram(GLuint program)
	{
		cout << "Calling glUseProgram." << endl;
		return Originals::gl_core::UseProgram(program);
	}
}
