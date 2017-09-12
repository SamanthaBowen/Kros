#include <iostream>

#include "Implementation/ProcedureMap.hpp"
#include "Originals/gl_core.hpp"
#include <GL/gl.h>

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

extern "C"
{
	void glDebugMessageCallback(GLDEBUGPROC callback, const void *userParam)
	{
		Originals::gl_core::DebugMessageCallback(callback, userParam);
	}

	void glDebugMessageControl(GLenum source, GLenum type, GLenum severity, GLsizei count, const GLuint *ids, GLboolean enabled)
	{
		Originals::gl_core::DebugMessageControl(source, type, severity, count, ids, enabled);
	}

	void glFinish()
	{
		Originals::gl_core::Finish();
	}

	void glFlush()
	{
		Originals::gl_core::Flush();
	}
}

#define DEFINE_PROCEDURE(name) static Unicorn::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glDebugMessageCallback);
DEFINE_PROCEDURE(glDebugMessageControl);
DEFINE_PROCEDURE(glFinish);
DEFINE_PROCEDURE(glFlush);
