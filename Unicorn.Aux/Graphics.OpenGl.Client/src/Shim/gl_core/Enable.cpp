#include <iostream>

#include "Originals/gl_core.hpp"
#include <GL/gl.h>

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

extern "C"
{
	GLboolean glIsEnabled(GLenum cap)
	{
		return Originals::gl_core::IsEnabled(cap);
	}

	GLboolean glIsEnabledi(GLenum cap, GLuint index)
	{
		return Originals::gl_core::IsEnabledi(cap, index);
	}

	void glEnable(GLenum cap)
	{
		cout << "Calling glEnable." << endl;
		Originals::gl_core::Enable(cap);
	}

	void glDisable(GLenum cap)
	{
		cout << "Calling glDisable." << endl;
		Originals::gl_core::Disable(cap);
	}

	void glEnablei(GLenum cap, GLuint index)
	{
		cout << "Calling glEnable." << endl;
		Originals::gl_core::Enablei(cap, index);
	}

	void glDisablei(GLenum cap, GLuint index)
	{
		cout << "Calling glEnable." << endl;
		Originals::gl_core::Disablei(cap, index);
	}
}
