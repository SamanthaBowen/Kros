#include <iostream>

#include "Implementation/ProcedureMap.hpp"
#include "Originals/gl_core.hpp"
#include <GL/gl.h>

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

extern "C"
{
	void glReadPixels(GLint x, GLint y, GLsizei width, GLsizei height, GLenum format, GLenum type, GLvoid *data)
	{
		Originals::gl_core::ReadPixels(x, y, width, height, format, type, data);
	}

	void glBlendEquationSeparate(GLenum modeRGB, GLenum modeAlpha)
	{
		Originals::gl_core::BlendEquationSeparate(modeRGB, modeAlpha);
	}

	void glBlendEquationSeparatei(GLuint buf, GLenum modeRGB, GLenum modeAlpha)
	{
		Originals::gl_core::BlendEquationSeparatei(buf, modeRGB, modeAlpha);
	}

	void glBlendFunc(GLenum sfactor, GLenum dfactor)
	{
		Originals::gl_core::BlendFunc(sfactor, dfactor);
	}

	void glBlendFunci(GLuint buf, GLenum sfactor, GLenum dfactor)
	{
		Originals::gl_core::BlendFunci(buf, sfactor, dfactor);
	}

	void glBlendFuncSeparate(GLenum srcRGB, GLenum dstRGB, GLenum srcAlpha, GLenum dstAlpha)
	{
		Originals::gl_core::BlendFuncSeparate(srcRGB, dstRGB, srcAlpha, dstAlpha);
	}

	void glBlenFuncSeparatei(GLuint buf, GLenum srcRGB, GLenum dstRGB, GLenum srcAlpha, GLenum dstAlpha)
	{
		Originals::gl_core::BlendFuncSeparatei(buf, srcRGB, dstRGB, srcAlpha, dstAlpha);
	}
}

#define DEFINE_PROCEDURE(name) static Unicorn::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glReadPixels);
DEFINE_PROCEDURE(glBlendEquationSeparate);
DEFINE_PROCEDURE(glBlendEquationSeparatei);
DEFINE_PROCEDURE(glBlendFunc);
DEFINE_PROCEDURE(glBlendFunci);
DEFINE_PROCEDURE(glBlendFuncSeparate);
DEFINE_PROCEDURE(glBlenFuncSeparatei);
