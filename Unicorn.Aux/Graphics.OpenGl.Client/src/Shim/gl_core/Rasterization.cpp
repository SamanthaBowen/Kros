#include "Implementation/ProcedureMap.hpp"
#include "Originals/gl_core.hpp"
#include <GL/gl.h>

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

extern "C"
{
	void glCullFace(GLenum mode)
	{
		Originals::gl_core::CullFace(mode);
	}

	void glFrontFace(GLenum mode)
	{
		Originals::gl_core::FrontFace(mode);
	}

	void glPolygonMode(GLenum face, GLenum mode)
	{
		Originals::gl_core::PolygonMode(face, mode);
	}

	void glPolygonOffset(GLfloat factor, GLfloat units)
	{
		Originals::gl_core::PolygonOffset(factor, units);
	}
}

#define DEFINE_PROCEDURE(name) static Unicorn::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glCullFace);
DEFINE_PROCEDURE(glFrontFace);
DEFINE_PROCEDURE(glPolygonMode);
DEFINE_PROCEDURE(glPolygonOffset);
