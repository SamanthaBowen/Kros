#include <iostream>

#include "Originals/gl_core.hpp"
#include <GL/gl.h>

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

extern "C"
{
	void glFinish()
	{
		Originals::gl_core::Finish();
	}

	void glFlush()
	{
		Originals::gl_core::Flush();
	}
}
