#include <iostream>
#include <GL/gl.h>

#include "Originals/Libraries.hpp"

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

extern "C"
{
	// TODO: glVertex2

	void glVertex3s(GLshort x, GLshort y, GLshort z)
	{
		static const auto original = Originals::GetOriginalGl<decltype(glVertex3s)>("glVertex3s");

		cout << "Calling glVertex3s." << endl;
		return original(x, y, z);
	}

	void glVertex3i(GLint x, GLint y, GLint z)
	{
		static const auto original = Originals::GetOriginalGl<decltype(glVertex3i)>("glVertex3i");

		cout << "Calling glVertex3i." << endl;
		return original(x, y, z);
	}

	void glVertex3f(GLfloat x, GLfloat y, GLfloat z)
	{
		static const auto original = Originals::GetOriginalGl<decltype(glVertex3f)>("glVertex3f");

		cout << "Calling glVertex3f." << endl;
		return original(x, y, z);
	}

	void glVertex3d(GLdouble x, GLdouble y, GLdouble z)
	{
		static const auto original = Originals::GetOriginalGl<decltype(glVertex3d)>("glVertex3d");

		cout << "Calling glVertex3d." << endl;
		return original(x, y, z);
	}
}
