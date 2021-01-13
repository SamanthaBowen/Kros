#include <iostream>

#include "Implementation/Context.hpp"
#include "Implementation/ProcedureMap.hpp"

#define GL_GLEXT_PROTOTYPES
#include <GL/glext.h>

using namespace std;
using namespace Kros::Aux::Graphics::OpenGl::detail;

extern "C"
{
	void glBlendEquationSeparateEXT(GLenum modeRGB, GLenum modeAlpha)
	{
		glBlendEquationSeparate(modeRGB, modeAlpha);
	}
}

#define DEFINE_PROCEDURE(name) static Kros::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glBlendEquationSeparateEXT);
