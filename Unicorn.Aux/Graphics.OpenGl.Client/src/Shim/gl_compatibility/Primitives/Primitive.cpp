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

	void glMaterialf(GLenum face, GLenum pname, GLfloat param)
	{
		static const auto original = Originals::GetOriginalGl<decltype(glMaterialf)>("glMaterialf");

		cout << "Calling glMaterialf." << endl;
		return original(face, pname, param);
	}

	void glMateriali(GLenum face, GLenum pname, GLint param)
	{
		static const auto original = Originals::GetOriginalGl<decltype(glMateriali)>("glMateriali");

		cout << "Calling glMateriali." << endl;
		return original(face, pname, param);
	}

	void glMaterialfv(GLenum face, GLenum pname, const GLfloat *params)
	{
		static const auto original = Originals::GetOriginalGl<decltype(glMaterialfv)>("glMaterialfv");

		cout << "Calling glMaterialfv." << endl;
		return original(face, pname, params);
	}

	void glMaterialiv(GLenum face, GLenum pname, const GLint *params)
	{
		static const auto original = Originals::GetOriginalGl<decltype(glMaterialiv)>( "glMaterialiv");

		cout << "Calling glMaterialiv." << endl;
		return original(face, pname, params);
	}

	void glShadeModel(GLenum mode)
	{
		static const auto original = Originals::GetOriginalGl<decltype(glShadeModel)>("glShadeModel");

		cout << "Calling glShadeModel." << endl;
		return original(mode);
	}
}
