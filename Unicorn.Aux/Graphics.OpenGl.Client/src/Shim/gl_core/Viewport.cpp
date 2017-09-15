#include <iostream>

#include "Implementation/Context.hpp"
#include "Implementation/ProcedureMap.hpp"
#include "Originals/gl_core.hpp"
#include <GL/gl.h>

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

extern "C"
{
	void glViewport(GLint x, GLint y, GLsizei width, GLsizei height)
	{
		Context::CurrentContext->SetViewport(x, y, width, height);
	}

	void glScissor(GLint x, GLint y, GLsizei width, GLsizei height)
	{
		Context::CurrentContext->SetScissor(x, y, width, height);
	}

	// TODO: Doesn't glDepthRange need to be intercepted for Framebuffer 0?

	void glDepthRange(GLdouble nearVal, GLdouble farVal)
	{
		Originals::gl_core::DepthRange(nearVal, farVal);
	}

	void glDepthRangef(GLfloat nearVal, GLfloat farVal)
	{
		Originals::gl_core::DepthRangef(nearVal, farVal);
	}
}

#define DEFINE_PROCEDURE(name) static Unicorn::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glViewport);
DEFINE_PROCEDURE(glScissor);
DEFINE_PROCEDURE(glDepthRange);
DEFINE_PROCEDURE(glDepthRangef);
