#include "Implementation/ProcedureMap.hpp"
#include "Originals/gl_core.hpp"
#include <GL/gl.h>

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

extern "C"
{
	void glDepthFunc(GLenum func)
	{
		Originals::gl_core::DepthFunc(func);
	}

	void glStencilFunc(GLenum func, GLint ref, GLuint mask)
	{
		Originals::gl_core::StencilFunc(func, ref, mask);
	}

	void glStencilFuncSeparate(GLenum face, GLenum func, GLint ref, GLuint mask)
	{
		Originals::gl_core::StencilFuncSeparate(face, func, ref, mask);
	}

	void glStencilOp(GLenum sfail, GLenum dpfail, GLenum dppass)
	{
		Originals::gl_core::StencilOp(sfail, dpfail, dppass);
	}

	void glStencilOpSeparate(GLenum face, GLenum sfail, GLenum dpfail, GLenum dppass)
	{
		Originals::gl_core::StencilOpSeparate(face, sfail, dpfail, dppass);
	}
}

#define DEFINE_PROCEDURE(name) static Unicorn::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glDepthFunc);
DEFINE_PROCEDURE(glStencilFunc);
DEFINE_PROCEDURE(glStencilFuncSeparate);
DEFINE_PROCEDURE(glStencilOp);
DEFINE_PROCEDURE(glStencilOpSeparate);
