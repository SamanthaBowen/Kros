#include <iostream>
#include <GL/gl.h>

#include "Originals/Libraries.hpp"

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

extern "C"
{
	void glMatrixMode(GLenum mode)
	{
		static const auto original = Originals::GetOriginalGl<decltype(glMatrixMode)>("glMatrixMode");

		cout << "Calling glMatrixMode." << endl;
		original(mode);
	}

	void glPushMatrix()
	{
		static const auto original = Originals::GetOriginalGl<decltype(glPushMatrix)>("glPushMatrix");

		cout << "Calling glPushMatrix." << endl;
		original();
	}

	void glPopMatrix()
	{
		static const auto original = Originals::GetOriginalGl<decltype(glPopMatrix)>("glPopMatrix");

		cout << "Calling glPopMatrix." << endl;
		original();
	}

	void glLoadMatrixd(const GLdouble *m)
	{
		static const auto original = Originals::GetOriginalGl<decltype(glLoadMatrixd)>("glLoadMatrixd");

		cout << "Calling glLoadMatrixd." << endl;
		original(m);
	}

	void glLoadMatrixf(const GLfloat *m)
	{
		static const auto original = Originals::GetOriginalGl<decltype(glLoadMatrixf)>("glLoadMatrixf");

		cout << "Calling glLoadMatrixf." << endl;
		original(m);
	}

	void glLoadIdentity()
	{
		static const auto original = Originals::GetOriginalGl<decltype(glLoadIdentity)>("glLoadIdentity");

		cout << "Calling glLoadIdentity." << endl;
		original();
	}

	void glFrustrum(GLdouble left, GLdouble right, GLdouble bottom, GLdouble top, GLdouble nearVal, GLdouble farVal)
	{
		static const auto original = Originals::GetOriginalGl<decltype(glFrustrum)>("glFrustrum");

		cout << "Calling glFrustrum." << endl;
		original(left, right, bottom, top, nearVal, farVal);
	}

	void glTranslated(GLdouble x, GLdouble y, GLdouble z)
	{
		static const auto original = Originals::GetOriginalGl<decltype(glTranslated)>("glTranslated");

		cout << "Calling glTranslated." << endl;
		original(x, y, z);
	}

	void glTranslatef(GLfloat x, GLfloat y, GLfloat z)
	{
		static const auto original = Originals::GetOriginalGl<decltype(glTranslatef)>("glTranslatef");

		cout << "Calling glTranslatef." << endl;
		original(x, y, z);
	}

	void glRotated(GLdouble angle, GLdouble x, GLdouble y, GLdouble z)
	{
		static const auto original = Originals::GetOriginalGl<decltype(glRotated)>("glRotated");

		cout << "Calling glRotated." << endl;
		original(angle, x, y, z);
	}

	void glRotatef(GLfloat angle, GLfloat x, GLfloat y, GLfloat z)
	{
		static const auto original = Originals::GetOriginalGl<decltype(glRotatef)>("glRotatef");

		cout << "Calling glRotatef." << endl;
		original(angle, x, y, z);
	}
}
