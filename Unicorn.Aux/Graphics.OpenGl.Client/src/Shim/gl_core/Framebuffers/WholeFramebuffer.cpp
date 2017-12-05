#include "Implementation/Context.hpp"
#include "Implementation/ProcedureMap.hpp"

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

static inline auto GetDrawFramebufferTarget()
{
	return Context::GetCurrent()->GetFramebufferLayer()->GetDrawFramebufferTarget();
}

extern "C"
{
	void glClear(GLbitfield mask)
	{
		GetDrawFramebufferTarget().Clear(mask);
	}

	void glClearColor(GLfloat red, GLfloat green, GLfloat blue, GLfloat alpha)
	{
		GetDrawFramebufferTarget().SetClearColor(red, green, blue, alpha);
	}

	void glClearDepth(GLdouble depth)
	{
		GetDrawFramebufferTarget().SetClearDepth(depth);
	}

	void glClearDepthf(GLfloat depth)
	{
		GetDrawFramebufferTarget().SetClearDepth(depth);
	}

	void glClearStencil(GLint s)
	{
		GetDrawFramebufferTarget().SetClearStencil(s);
	}

	void glColorMask(GLboolean red, GLboolean green, GLboolean blue, GLboolean alpha)
	{
		GetDrawFramebufferTarget().SetColorMask(red != GL_FALSE, green != GL_FALSE, blue != GL_FALSE, alpha != GL_FALSE);
	}

	void glColorMaski(GLuint buf, GLboolean red, GLboolean green, GLboolean blue, GLboolean alpha)
	{
		GetDrawFramebufferTarget().SetColorMask(buf, red != GL_FALSE, green != GL_FALSE, blue != GL_FALSE, alpha != GL_FALSE);
	}

	void glDepthMask(GLboolean flag)
	{
		GetDrawFramebufferTarget().SetDepthMask(flag != GL_FALSE);
	}

	void glStencilMask(GLuint mask)
	{
		GetDrawFramebufferTarget().SetStencilMask(mask);
	}

	void glStencilMaskSeparate(GLenum face, GLuint mask)
	{
		GetDrawFramebufferTarget().SetStencilMask(face, mask);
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
