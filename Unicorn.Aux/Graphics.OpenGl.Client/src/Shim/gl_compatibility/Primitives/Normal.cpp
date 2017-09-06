#include <iostream>
#include <GL/gl.h>

#include "Originals/Libraries.hpp"

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

extern "C"
{
	void glNormal3b(GLbyte x, GLbyte y, GLbyte z)
	{
		static const auto original = Originals::GetOriginalGl<decltype(glNormal3b)>("glNormal3b");

		cout << "Calling glNormal3b." << endl;
		return original(x, y, z);
	}

	void glNormal3d(GLdouble x, GLdouble y, GLdouble z)
	{
		static const auto original = Originals::GetOriginalGl<decltype(glNormal3d)>("glNormal3d");

		cout << "Calling glNormal3d." << endl;
		return original(x, y, z);
	}

	void glNormal3f(GLfloat x, GLfloat y, GLfloat z)
	{
		static const auto original = Originals::GetOriginalGl<decltype(glNormal3f)>("glNormal3f");

		cout << "Calling glNormal3f." << endl;
		return original(x, y, z);
	}

	void glNormal3i(GLint x, GLint y, GLint z)
	{
		static const auto original = Originals::GetOriginalGl<decltype(glNormal3i)>("glNormal3i");

		cout << "Calling glNormal3i." << endl;
		return original(x, y, z);
	}

	void glNormal3s(GLshort x, GLshort y, GLshort z)
	{
		static const auto original = Originals::GetOriginalGl<decltype(glNormal3s)>("glNormal3s");

		cout << "Calling glNormal3s." << endl;
		return original(x, y, z);
	}
}
