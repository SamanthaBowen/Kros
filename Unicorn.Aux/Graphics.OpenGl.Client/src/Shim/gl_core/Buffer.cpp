#include <iostream>

#include "Originals/gl_core.hpp"
#include <GL/gl.h>

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

extern "C"
{
	void glClear(GLbitfield mask)
	{
		cout << "Calling glClear." << endl;
		Originals::gl_core::Clear(mask);
	}
}
