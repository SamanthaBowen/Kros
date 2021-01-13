#include <iostream>

#include "Implementation/Context.hpp"
#include "Implementation/ProcedureMap.hpp"
#include <GL/glcorearb.h>

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

static inline Context *GetContext()
{
	return Context::GetCurrent();
}

extern "C"
{
	GLboolean glIsEnabled(GLenum cap)
	{
		return GetContext()->GetIsEnabled(cap) ? GL_TRUE : GL_FALSE;
	}

	GLboolean glIsEnabledi(GLenum cap, GLuint index)
	{
		return GetContext()->GetIsEnabled(cap, index) ? GL_TRUE : GL_FALSE;
	}

	void glEnable(GLenum cap)
	{
		GetContext()->SetIsEnabled(cap, true);
	}

	void glDisable(GLenum cap)
	{
		GetContext()->SetIsEnabled(cap, false);
	}

	void glEnablei(GLenum cap, GLuint index)
	{
		GetContext()->SetIsEnabled(cap, index, true);
	}

	void glDisablei(GLenum cap, GLuint index)
	{
		GetContext()->SetIsEnabled(cap, index, false);
	}
}

#define DEFINE_PROCEDURE(name) static Unicorn::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glIsEnabled);
DEFINE_PROCEDURE(glIsEnabledi);
DEFINE_PROCEDURE(glEnable);
DEFINE_PROCEDURE(glDisable);
DEFINE_PROCEDURE(glEnablei);
DEFINE_PROCEDURE(glDisablei);
