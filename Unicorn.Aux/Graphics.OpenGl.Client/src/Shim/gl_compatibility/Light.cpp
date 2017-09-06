#include <iostream>
#include <GL/gl.h>

#include "Originals/Libraries.hpp"

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

extern "C"
{
	void glLightf(GLenum light, GLenum pname, GLfloat param)
	{
		static const auto original = Originals::GetOriginalGl<decltype(glLightf)>("glLightf");

		cout << "Calling glLightf." << endl;
		original(light, pname, param);
	}

	void glLighti(GLenum light, GLenum pname, GLint param)
	{
		static const auto original = Originals::GetOriginalGl<decltype(glLighti)>("glLighti");

		cout << "Calling glLighti." << endl;
		original(light, pname, param);
	}

	void glLightfv(GLenum light, GLenum pname, const GLfloat *params)
	{
		static const auto original = Originals::GetOriginalGl<decltype(glLightfv)>("glLightfv");

		cout << "Calling glLightfv." << endl;
		original(light, pname, params);
	}

	void glLightiv(GLenum light, GLenum pname, const GLint *params)
	{
		static const auto original = Originals::GetOriginalGl<decltype(glLightiv)>("glLightiv");

		cout << "Calling glLightiv." << endl;
		original(light, pname, params);
	}
}
