#include "Implementation/Context.hpp"
#include "Implementation/ProcedureMap.hpp"
#include <GL/gl.h>

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

extern "C"
{
	void glBlendColor(GLfloat red, GLfloat green, GLfloat blue, GLfloat alpha)
	{
		Context::CurrentContext->GetPostFragmentLayer()->SetBlendColor(red, green, blue, alpha);
	}

	void glBlendEquation(GLenum mode)
	{
		Context::CurrentContext->GetPostFragmentLayer()->SetBlendEquation(mode);
	}

	void glBlendEquationi(GLuint buf, GLenum mode)
	{
		Context::CurrentContext->GetPostFragmentLayer()->SetBufferBlendEquation(buf ,mode);
	}

	void glBlendEquationSeparate(GLenum modeRGB, GLenum modeAlpha)
	{
		Context::CurrentContext->GetPostFragmentLayer()->SetBlendEquation(modeRGB, modeAlpha);
	}

	void glBlendEquationSeparatei(GLuint buf, GLenum modeRGB, GLenum modeAlpha)
	{
		Context::CurrentContext->GetPostFragmentLayer()->SetBufferBlendEquation(buf, modeRGB, modeAlpha);
	}

	void glBlendFunc(GLenum sfactor, GLenum dfactor)
	{
		Context::CurrentContext->GetPostFragmentLayer()->SetBlendFunction(sfactor, dfactor);
	}

	void glBlendFunci(GLuint buf, GLenum sfactor, GLenum dfactor)
	{
		Context::CurrentContext->GetPostFragmentLayer()->SetBufferBlendFunction(buf, sfactor, dfactor);
	}

	void glBlendFuncSeparate(GLenum srcRGB, GLenum dstRGB, GLenum srcAlpha, GLenum dstAlpha)
	{
		Context::CurrentContext->GetPostFragmentLayer()->SetBlendFunction(srcRGB, dstRGB, srcAlpha, dstAlpha);
	}

	void glBlenFuncSeparatei(GLuint buf, GLenum srcRGB, GLenum dstRGB, GLenum srcAlpha, GLenum dstAlpha)
	{
		Context::CurrentContext->GetPostFragmentLayer()->SetBufferBlendFunction(buf, srcRGB, dstRGB, srcAlpha, dstAlpha);
	}

	void glDepthFunc(GLenum func)
	{
		Context::CurrentContext->GetPostFragmentLayer()->SetDepthFunction(func);
	}

	void glLogicOp(GLenum opcode)
	{
		Context::CurrentContext->GetPostFragmentLayer()->SetLogicOp(opcode);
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

DEFINE_PROCEDURE(glBlendColor);
DEFINE_PROCEDURE(glBlendEquation);
DEFINE_PROCEDURE(glBlendEquationi);
DEFINE_PROCEDURE(glBlendEquationSeparate);
DEFINE_PROCEDURE(glBlendEquationSeparatei);
DEFINE_PROCEDURE(glBlendFunc);
DEFINE_PROCEDURE(glBlendFunci);
DEFINE_PROCEDURE(glBlendFuncSeparate);
DEFINE_PROCEDURE(glBlenFuncSeparatei);
DEFINE_PROCEDURE(glDepthFunc);
DEFINE_PROCEDURE(glLogicOp);
DEFINE_PROCEDURE(glStencilFunc);
DEFINE_PROCEDURE(glStencilFuncSeparate);
DEFINE_PROCEDURE(glStencilOp);
DEFINE_PROCEDURE(glStencilOpSeparate);
