#include <iostream>

#include "Implementation/ProcedureMap.hpp"
#include "Originals/gl_core.hpp"
#include <GL/gl.h>

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

extern "C"
{
	GLboolean glIsEnabled(GLenum cap)
	{
		return Originals::gl_core::IsEnabled(cap);
	}

	GLboolean glIsEnabledi(GLenum cap, GLuint index)
	{
		return Originals::gl_core::IsEnabledi(cap, index);
	}

	void glEnable(GLenum cap)
	{
		Originals::gl_core::Enable(cap);
	}

	void glDisable(GLenum cap)
	{
		Originals::gl_core::Disable(cap);
	}

	void glEnablei(GLenum cap, GLuint index)
	{
		Originals::gl_core::Enablei(cap, index);
	}

	void glDisablei(GLenum cap, GLuint index)
	{
		Originals::gl_core::Disablei(cap, index);
	}
}

#define DEFINE_PROCEDURE(name) static Unicorn::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glIsEnabled);
DEFINE_PROCEDURE(glIsEnabledi);
DEFINE_PROCEDURE(glEnable);
DEFINE_PROCEDURE(glDisable);
DEFINE_PROCEDURE(glEnablei);
DEFINE_PROCEDURE(glDisablei);
