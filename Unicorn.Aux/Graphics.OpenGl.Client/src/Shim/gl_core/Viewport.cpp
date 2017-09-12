#include <iostream>

#include "Implementation/ProcedureMap.hpp"
#include "Originals/gl_core.hpp"
#include <GL/gl.h>

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

extern "C"
{
	void glViewport(GLint x, GLint y, GLsizei width, GLsizei height)
	{
		Originals::gl_core::Viewport(x, y, width, height);
	}

	void glScissor(GLint x, GLint y, GLsizei width, GLsizei height)
	{
		Originals::gl_core::Scissor(x, y, width, height);
	}
}

#define DEFINE_PROCEDURE(name) static Unicorn::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glViewport);
DEFINE_PROCEDURE(glScissor);
