#include <iostream>
#include <GL/gl.h>

#include "Originals/Libraries.hpp"

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

extern "C"
{
	void glBegin(GLenum mode)
	{
		static const auto original = Originals::GetOriginalGl<decltype(glBegin)>("glBegin");
		return original(mode);
	}

	void glEnd()
	{
		cerr << "Calling glEnd." << endl;

		static const auto original = Originals::GetOriginalGl<decltype(glEnd)>("glEnd");
		return original();
	}

	void glShadeModel(GLenum mode)
	{
		static const auto original = Originals::GetOriginalGl<decltype(glShadeModel)>("glShadeModel");
		return original(mode);
	}
}
