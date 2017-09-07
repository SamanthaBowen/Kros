#include <iostream>

#include "Originals/gl_core.hpp"
#include <GL/gl.h>

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

extern "C"
{
	void glReadBuffer(GLenum mode)
	{
		Originals::gl_core::ReadBuffer(mode);
	}

	void glReadPixels(GLint x, GLint y, GLsizei width, GLsizei height, GLenum format, GLenum type, GLvoid *data)
	{
		Originals::gl_core::ReadPixels(x, y, width, height, format, type, data);
	}
}
