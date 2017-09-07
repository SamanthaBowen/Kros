#include <iostream>

#include "Originals/gl_core.hpp"
#include <GL/gl.h>

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

extern "C"
{
	void glPixelStoref(GLenum pname, GLfloat param)
	{
		Originals::gl_core::PixelStoref(pname, param);
	}

	void glPixelStorei(GLenum pname, GLint param)
	{
		Originals::gl_core::PixelStorei(pname, param);
	}
}
