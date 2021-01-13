#include <iostream>

#include "Implementation/Context.hpp"
#include "Implementation/ProcedureMap.hpp"

#define GL_GLEXT_PROTOTYPES
#include <GL/glext.h>

extern "C"
{
	void glActiveTextureARB(GLenum texture)
	{
		glActiveTexture(texture);
	}

	void glClientActiveTextureARB(GLenum texture)
	{
		glClientActiveTexture(texture);
	}
}

#define DEFINE_PROCEDURE(name) static Unicorn::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glActiveTextureARB);
DEFINE_PROCEDURE(glClientActiveTextureARB);
