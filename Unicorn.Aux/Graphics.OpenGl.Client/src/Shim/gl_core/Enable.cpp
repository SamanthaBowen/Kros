#include <iostream>

#include "Implementation/Context.hpp"
#include "Implementation/ProcedureMap.hpp"
#include <GL/gl.h>

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

extern "C"
{
	GLboolean glIsEnabled(GLenum cap)
	{
		return Context::CurrentContext->GetIsEnabled(cap) ? GL_TRUE : GL_FALSE;
	}

	GLboolean glIsEnabledi(GLenum cap, GLuint index)
	{
		return Context::CurrentContext->GetIsEnabled(cap, index) ? GL_TRUE : GL_FALSE;
	}

	void glEnable(GLenum cap)
	{
		Context::CurrentContext->SetIsEnabled(cap, true);
	}

	void glDisable(GLenum cap)
	{
		Context::CurrentContext->SetIsEnabled(cap, false);
	}

	void glEnablei(GLenum cap, GLuint index)
	{
		Context::CurrentContext->SetIsEnabled(cap, index, true);
	}

	void glDisablei(GLenum cap, GLuint index)
	{
		Context::CurrentContext->SetIsEnabled(cap, index, false);
	}
}

#define DEFINE_PROCEDURE(name) static Unicorn::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glIsEnabled);
DEFINE_PROCEDURE(glIsEnabledi);
DEFINE_PROCEDURE(glEnable);
DEFINE_PROCEDURE(glDisable);
DEFINE_PROCEDURE(glEnablei);
DEFINE_PROCEDURE(glDisablei);
