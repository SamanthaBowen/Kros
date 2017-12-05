#include <iostream>

#include "Implementation/Context.hpp"
#include "Implementation/ProcedureMap.hpp"
#include <GL/glcorearb.h>

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

static inline DebugLayer *GetDebugMessageLayer()
{
	return Context::GetCurrent()->GetDebugLayer();
}

extern "C"
{
	void glDebugMessageCallback(GLDEBUGPROC callback, const void *userParam)
	{
		GetDebugMessageLayer()->SetCallback(callback, userParam);
	}

	void glDebugMessageControl(GLenum source, GLenum type, GLenum severity, GLsizei count, const GLuint *ids, GLboolean enabled)
	{
		GetDebugMessageLayer()->SetControl(source, type, severity, count, ids, enabled != GL_FALSE);
	}
}

#define DEFINE_PROCEDURE(name) static Unicorn::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glDebugMessageCallback);
DEFINE_PROCEDURE(glDebugMessageControl);
