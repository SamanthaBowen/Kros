#include <iostream>

#include "Implementation/ProcedureMap.hpp"
#include "Originals/gl_core.hpp"
#include <GL/gl.h>

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

extern "C"
{
	void glGenBuffers(GLsizei n, GLuint *buffers)
	{
		cout << "Calling glGenBuffers." << endl;
		Originals::gl_core::GenBuffers(n, buffers);
	}

	void glBindBuffer(GLenum target, GLuint buffer)
	{
		cout << "Calling glBindBuffer." << endl;
		Originals::gl_core::BindBuffer(target, buffer);
	}

	void glBufferData(GLenum target, GLsizeiptr size, const GLvoid *data, GLenum usage)
	{
		cout << "Calling glBufferData." << endl;
		Originals::gl_core::BufferData(target, size, data, usage);
	}
}

#define DEFINE_PROCEDURE(name) static Unicorn::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glGenBuffers);
DEFINE_PROCEDURE(glBindBuffer);
DEFINE_PROCEDURE(glBufferData);
