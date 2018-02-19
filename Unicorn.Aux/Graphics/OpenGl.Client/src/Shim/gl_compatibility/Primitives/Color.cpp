#include <iostream>
#include <GL/gl.h>

#include "Originals/Libraries.hpp"

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

extern "C"
{
	// TODO: All glColor* variants.

	void glColor4f(GLfloat red, GLfloat green, GLfloat blue, GLfloat alpha)
	{
		static bool called = false;
		static const auto original = Originals::GetOriginalGl<decltype(glColor4f)>("glColor4f");

		if (!called)
		{
			cout << "glColor4f called." << endl;
			called = true;
		}

		return original(red, green, blue, alpha);
	}

	void glColor4ub(GLubyte red, GLubyte green, GLubyte blue, GLubyte alpha)
	{
		static bool called = false;
		static const auto original = Originals::GetOriginalGl<decltype(glColor4ub)>("glColor4ub");

		if (!called)
		{
			cout << "Calling glColor4ub." << endl;
			called = true;
		}

		return original(red, green, blue, alpha);
	}
}
