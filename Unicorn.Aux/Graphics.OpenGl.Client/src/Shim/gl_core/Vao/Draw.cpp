#include <iostream>

#include "Originals/gl_core.hpp"
#include <GL/gl.h>

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

extern "C"
{
	void glDrawArrays(GLenum mode, GLint first, GLsizei count)
	{
		Originals::gl_core::DrawArrays(mode, first, count);
	}
}
