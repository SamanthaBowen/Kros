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

		cout << "Calling glBegin." << endl;
		return original(mode);
	}

	void glEnd()
	{
		static const auto original = Originals::GetOriginalGl<decltype(glEnd)>("glEnd");

		cout << "Calling glEnd." << endl;
		return original();
	}

	void glShadeModel(GLenum mode)
	{
		static const auto original = Originals::GetOriginalGl<decltype(glShadeModel)>("glShadeModel");

		cout << "Calling glShadeModel." << endl;
		return original(mode);
	}
}
