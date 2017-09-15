#include "Implementation/ProcedureMap.hpp"
#include "Implementation/Context.hpp"
#include "Originals/gl_core/Framebuffer.hpp"

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

extern "C"
{
	void glClear(GLbitfield mask)
	{
		Originals::gl_core::Clear(mask);
	}

	void glClearColor(GLfloat red, GLfloat green, GLfloat blue, GLfloat alpha)
	{
		Originals::gl_core::ClearColor(red, green, blue, alpha);
	}

	void glClearDepth(GLdouble depth)
	{
		Originals::gl_core::ClearDepth(depth);
	}

	void glClearDepthf(GLfloat depth)
	{
		Originals::gl_core::ClearDepthf(depth);
	}

	void glClearStencil(GLint s)
	{
		Originals::gl_core::ClearStencil(s);
	}

	void glColorMask(GLboolean red, GLboolean green, GLboolean blue, GLboolean alpha)
	{
		Originals::gl_core::ColorMask(red, green, blue, alpha);
	}

	void glColorMaski(GLuint buf, GLboolean red, GLboolean green, GLboolean blue, GLboolean alpha)
	{
		Originals::gl_core::ColorMaski(buf, red, green, blue, alpha);
	}

	void glDepthMask(GLboolean flag)
	{
		Originals::gl_core::DepthMask(flag);
	}

	void glStencilMask(GLuint mask)
	{
		Originals::gl_core::StencilMask(mask);
	}

	void glStencilMaskSeparate(GLenum face, GLuint mask)
	{
		Originals::gl_core::StencilMaskSeparate(face, mask);
	}
}

#define DEFINE_PROCEDURE(name) static Unicorn::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glClear);
DEFINE_PROCEDURE(glClearColor);
DEFINE_PROCEDURE(glClearDepth);
DEFINE_PROCEDURE(glClearDepthf);
DEFINE_PROCEDURE(glClearStencil);
DEFINE_PROCEDURE(glColorMask);
DEFINE_PROCEDURE(glColorMaski);
DEFINE_PROCEDURE(glDepthMask);
DEFINE_PROCEDURE(glStencilMask);
DEFINE_PROCEDURE(glStencilMaskSeparate);
