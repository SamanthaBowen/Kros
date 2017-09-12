#include <iostream>
#include <GL/gl.h>

#include "Implementation/ProcedureMap.hpp"
#include "Originals/Libraries.hpp"

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

extern "C"
{
	void glVertexPointer(GLint size, GLenum type, GLsizei stride, const GLvoid *pointer)
	{
		static const auto original = Originals::GetOriginalGl<decltype(glVertexPointer)>("glVertexPointer");
		return original(size, type, stride, pointer);
	}

	void glColorPointer(GLint size, GLenum type, GLsizei stride, const GLvoid *pointer)
	{
		static const auto original = Originals::GetOriginalGl<decltype(glColorPointer)>("glColorPointer");
		return original(size, type, stride, pointer);
	}

	void glTexCoordPointer(GLint size, GLenum type, GLsizei stride, const GLvoid *pointer)
	{
		static const auto original = Originals::GetOriginalGl<decltype(glTexCoordPointer)>("glTexCoordPointer");
		return original(size, type, stride, pointer);
	}
}

#define DEFINE_PROCEDURE(name) static Unicorn::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glVertexPointer);
DEFINE_PROCEDURE(glColorPointer);
DEFINE_PROCEDURE(glTexCoordPointer);
