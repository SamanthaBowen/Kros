#include "Implementation/Context.hpp"
#include "Implementation/ProcedureMap.hpp"
#include <GL/gl.h>

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

extern "C"
{
	void glDepthFunc(GLenum func)
	{
		Context::CurrentContext->GetPostFragmentLayer()->SetDepthFunction(func);
	}

	void glStencilFunc(GLenum func, GLint ref, GLuint mask)
	{
		Context::CurrentContext->GetPostFragmentLayer()->SetStencilFunction(func, ref, mask);
	}

	void glStencilFuncSeparate(GLenum face, GLenum func, GLint ref, GLuint mask)
	{
		Context::CurrentContext->GetPostFragmentLayer()->SetStencilFunction(face, func, ref, mask);
	}

	void glStencilOp(GLenum sfail, GLenum dpfail, GLenum dppass)
	{
		Context::CurrentContext->GetPostFragmentLayer()->SetStencilOp(sfail, dpfail, dppass);
	}

	void glStencilOpSeparate(GLenum face, GLenum sfail, GLenum dpfail, GLenum dppass)
	{
		Context::CurrentContext->GetPostFragmentLayer()->SetStencilOp(face, sfail, dpfail, dppass);
	}
}

#define DEFINE_PROCEDURE(name) static Unicorn::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glDepthFunc);
DEFINE_PROCEDURE(glStencilFunc);
DEFINE_PROCEDURE(glStencilFuncSeparate);
DEFINE_PROCEDURE(glStencilOp);
DEFINE_PROCEDURE(glStencilOpSeparate);
