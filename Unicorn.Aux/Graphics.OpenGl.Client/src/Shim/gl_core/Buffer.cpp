#include <iostream>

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

	void glClear(GLbitfield mask)
	{
		Originals::gl_core::Clear(mask);
	}

	void glClearColor(GLfloat red, GLfloat green, GLfloat blue, GLfloat alpha)
	{
		Originals::gl_core::ClearColor(red, green, blue, alpha);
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
