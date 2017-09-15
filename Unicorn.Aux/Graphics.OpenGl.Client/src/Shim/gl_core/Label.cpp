#include "Implementation/ProcedureMap.hpp"
#include "Originals/gl_core.hpp"
#include <GL/gl.h>

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

extern "C"
{
	void glObjectLabel(GLenum identifier, GLuint name, GLsizei length, const char *label)
	{
		Originals::gl_core::ObjectLabel(identifier, name, length, label);
	}

	void glObjectPtrLabel(const void *ptr, GLsizei length, const char *label)
	{
		Originals::gl_core::ObjectPtrLabel(ptr, length, label);
	}

	void glGetObjectLabel(GLenum identifier, GLuint name, GLsizei bufSize, GLsizei *length, char *label)
	{
		Originals::gl_core::GetObjectLabel(identifier, name, bufSize, length, label);
	}

	void glGetObjectPtrLabel(const void *ptr, GLsizei bufSize, GLsizei *length, char *label)
	{
		Originals::gl_core::GetObjectPtrLabel(ptr, bufSize, length, label);
	}
}

#define DEFINE_PROCEDURE(name) static Unicorn::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glObjectLabel);
DEFINE_PROCEDURE(glObjectPtrLabel);
DEFINE_PROCEDURE(glGetObjectLabel);
DEFINE_PROCEDURE(glGetObjectPtrLabel);
