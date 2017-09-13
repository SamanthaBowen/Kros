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
}

#define DEFINE_PROCEDURE(name) static Unicorn::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glViewport);
DEFINE_PROCEDURE(glScissor);
