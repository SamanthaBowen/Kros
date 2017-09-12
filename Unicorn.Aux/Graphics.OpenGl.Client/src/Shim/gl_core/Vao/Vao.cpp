#include <iostream>

#include "Implementation/ProcedureMap.hpp"
#include "Originals/gl_core.hpp"
#include <GL/gl.h>

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

extern "C"
{
	void glGenVertexArrays(GLsizei n, GLuint *arrays)
	{
		cout << "Calling glGenVertexArrays." << endl;
		Originals::gl_core::GenVertexArrays(n, arrays);
	}

	void glDeleteVertexArrays(GLsizei n, const GLuint *arrays)
	{
		cout << "Calling glDeleteVertexArrays." << endl;
		Originals::gl_core::DeleteVertexArrays(n, arrays);
	}

	void glBindVertexArray(GLuint array)
	{
		cout << "Calling glBindVertexArray." << endl;
		Originals::gl_core::BindVertexArray(array);
	}

	void glEnableVertexAttribArray(GLuint index)
	{
		cout << "Calling glEnableVertexAttribArray." << endl;
		Originals::gl_core::EnableVertexAttribArray(index);
	}

	void glDisableVertexAttribArray(GLuint index)
	{
		cout << "Calling glDisableVertexAttribArray." << endl;
		Originals::gl_core::DisableVertexAttribArray(index);
	}

	void glVertexAttribPointer(GLuint index, GLint size, GLenum type, GLboolean normalized, GLsizei stride, const GLvoid *pointer)
	{
		cout << "Calling glVertexAttribPointer." << endl;
		Originals::gl_core::VertexAttribPointer(index, size, type, normalized, stride, pointer);
	}

	void glVertexAttribIPointer(GLuint index, GLint size, GLenum type, GLsizei stride, const GLvoid *pointer)
	{
		cout << "Calling glVertexAttribIPointer." << endl;
		Originals::gl_core::VertexAttribIPointer(index, size, type, stride, pointer);
	}

	void glVertexAttribLPointer(GLuint index, GLint size, GLenum type, GLsizei stride, const GLvoid *pointer)
	{
		cout << "Calling glVertexAttribLPointer." << endl;
		Originals::gl_core::VertexAttribLPointer(index, size, type, stride, pointer);
	}
}

#define DEFINE_PROCEDURE(name) static Unicorn::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glGenVertexArrays);
DEFINE_PROCEDURE(glDeleteVertexArrays);
DEFINE_PROCEDURE(glBindVertexArray);
DEFINE_PROCEDURE(glEnableVertexAttribArray);
DEFINE_PROCEDURE(glDisableVertexAttribArray);
DEFINE_PROCEDURE(glVertexAttribPointer);
DEFINE_PROCEDURE(glVertexAttribIPointer);
DEFINE_PROCEDURE(glVertexAttribLPointer);
