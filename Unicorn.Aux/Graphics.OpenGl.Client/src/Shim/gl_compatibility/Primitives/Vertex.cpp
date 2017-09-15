#include <iostream>
#include <GL/gl.h>

#include "Originals/Libraries.hpp"

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

extern "C"
{
	void glVertex2s(GLshort x, GLshort y)
	{
		static const auto original = Originals::GetOriginalGl<decltype(glVertex2s)>("glVertex2s");
		return original(x, y);
	}

	void glVertex2i(GLint x, GLint y)
	{
		static const auto original = Originals::GetOriginalGl<decltype(glVertex2i)>("glVertex2i");
		return original(x, y);
	}

	void glVertex2f(GLfloat x, GLfloat y)
	{
		static const auto original = Originals::GetOriginalGl<decltype(glVertex2f)>("glVertex2f");
		return original(x, y);
	}

	void glVertex2d(GLdouble x, GLdouble y)
	{
		static const auto original = Originals::GetOriginalGl<decltype(glVertex2d)>("glVertex2d");
		return original(x, y);
	}

	void glVertex3s(GLshort x, GLshort y, GLshort z)
	{
		static const auto original = Originals::GetOriginalGl<decltype(glVertex3s)>("glVertex3s");
		return original(x, y, z);
	}

	void glVertex3i(GLint x, GLint y, GLint z)
	{
		static const auto original = Originals::GetOriginalGl<decltype(glVertex3i)>("glVertex3i");
		return original(x, y, z);
	}

	void glVertex3f(GLfloat x, GLfloat y, GLfloat z)
	{
		static const auto original = Originals::GetOriginalGl<decltype(glVertex3f)>("glVertex3f");
		return original(x, y, z);
	}

	void glVertex3d(GLdouble x, GLdouble y, GLdouble z)
	{
		static const auto original = Originals::GetOriginalGl<decltype(glVertex3d)>("glVertex3d");

		cout << "Calling glVertex3d." << endl;
		return original(x, y, z);
	}

	// TODO: glVertex4
	// TODO: glVertex*v
}
